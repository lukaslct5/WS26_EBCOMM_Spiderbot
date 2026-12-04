#include "LegControl.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <thread>

#if defined(SPIDEY_HAS_I2C)
#include "I2cBus.h"
#endif

namespace {
using namespace std::chrono_literals;

using Angles = std::array<int, 3>;

struct Leg {
    std::array<int, 3> channels;
    bool mirrored;
    double mountAngle;
    bool firstTripod;
};

// Numbering and channel assignments from Spider/Spider.md and the servo demo.
// Mount angles are measured from body +X toward +Y, which points forward.
constexpr std::array<Leg, 6> legs{{
    {{15, 14, 13}, false, 126.0, true},
    {{12, 11, 10}, false, 180.0, false},
    {{9, 8, 31}, false, -126.0, true},  // The outer servo sits on the other controller.
    {{16, 17, 18}, true, 54.0, false},
    {{19, 20, 21}, true, 0.0, true},
    {{22, 23, 27}, true, -54.0, false},
}};

constexpr std::array<std::uint8_t, 2> controllerAddresses{0x41, 0x40};

// Rounded servo angles from the idle and raised positions in SpiderTest/LegTest.cpp.
constexpr Angles idle{90, 157, 116};
constexpr Angles raised{90, 143, 114};
constexpr std::array<Angles, 5> motion{{
    idle, raised, {80, raised[1], raised[2]}, {100, raised[1], raised[2]}, idle
}};

constexpr double radiansPerDegree = 0.017453292519943295;
constexpr double neutralReachMm = 140.0;
constexpr double groundZMm = -14.0;
constexpr double halfStrideMm = 14.0;
constexpr double liftMm = 12.0;
constexpr double hipLengthMm = 33.0;
constexpr double upperLengthMm = 90.0;
constexpr double lowerLengthMm = 110.0;
constexpr int framesPerTransfer = 12;

Angles footAngles(const Leg& leg, double forwardMm, double heightMm)
{
    const double mount = leg.mountAngle * radiansPerDegree;
    const double x = neutralReachMm + std::sin(mount) * forwardMm;
    const double y = std::cos(mount) * forwardMm;
    const double z = groundZMm + heightMm;
    const double horizontal = std::hypot(x, y) - hipLengthMm;
    const double distance = std::hypot(horizontal, z);
    if (distance <= lowerLengthMm - upperLengthMm || distance >= lowerLengthMm + upperLengthMm) {
        throw std::runtime_error("Schritt liegt ausserhalb der Beinreichweite.");
    }

    // Inverse kinematics for the same three links as in RaspiLib's Leg.cpp.
    const double upperCos = (upperLengthMm * upperLengthMm + distance * distance
                             - lowerLengthMm * lowerLengthMm) / (2 * upperLengthMm * distance);
    const double kneeCos = (upperLengthMm * upperLengthMm + lowerLengthMm * lowerLengthMm
                            - distance * distance) / (2 * upperLengthMm * lowerLengthMm);
    const double yaw = 90.0 - std::atan2(y, x) / radiansPerDegree;
    const double upper = (std::atan2(z, horizontal) - std::acos(std::clamp(upperCos, -1.0, 1.0)))
                         / radiansPerDegree;
    const double lower = 180.0 - std::acos(std::clamp(kneeCos, -1.0, 1.0)) / radiansPerDegree;

    // The local horizontal coordinate already accounts for left/right at the yaw joint.
    const Angles angles{static_cast<int>(std::lround(yaw)),
                        static_cast<int>(std::lround(leg.mirrored ? 90.0 + upper : 90.0 - upper)),
                        static_cast<int>(std::lround(leg.mirrored ? 180.0 - lower : lower))};
    if (std::any_of(angles.begin(), angles.end(), [](int angle) { return angle < 0 || angle > 180; })) {
        throw std::runtime_error("Schritt liegt ausserhalb des Servo-Stellbereichs.");
    }
    return angles;
}

#if defined(SPIDEY_HAS_I2C)
constexpr int busNumber = 1;
constexpr std::uint8_t mode1 = 0x00;
constexpr std::uint8_t prescale = 0xFE;
constexpr std::uint8_t channelZeroOnLow = 0x06;
constexpr std::uint8_t restart = 0x80;
constexpr std::uint8_t externalClock = 0x40;
constexpr std::uint8_t autoIncrement = 0x20;
constexpr std::uint8_t sleep = 0x10;
constexpr std::uint8_t prescale50Hz = 121;  // round(25 MHz / (4096 * 50 Hz)) - 1

class ServoBus {
public:
    void prepareController(int controller)
    {
        if (initialized_[controller]) {
            return;
        }
        configure50Hz(controllerAddresses[controller]);
        initialized_[controller] = true;
    }

    void setAngle(int controller, int channel, int degrees)
    {
        // Same 500–2500 us servo pulse range as the original RaspiBlocks driver.
        const double pulseUs = 500.0 + degrees * (2000.0 / 180.0);
        const int ticks = static_cast<int>(pulseUs * 4095.0 / 20000.0);
        const auto reg = static_cast<std::uint8_t>(channelZeroOnLow + channel * 4);
        bus_.writeBlock(controllerAddresses[controller], reg, {
            0, 0, static_cast<std::uint8_t>(ticks & 0xFF),
            static_cast<std::uint8_t>(ticks >> 8)
        });
    }

private:
    I2cBus bus_{busNumber};
    std::array<bool, 2> initialized_{};

    void configure50Hz(std::uint8_t address)
    {
        const std::uint8_t mode = bus_.readByte(address, mode1);
        if (mode & externalClock) {
            throw std::runtime_error("PCA9685 ist auf externen Takt eingestellt.");
        }

        const auto awakeMode = static_cast<std::uint8_t>((mode & ~(sleep | restart)) | autoIncrement);
        if (bus_.readByte(address, prescale) != prescale50Hz) {
            bus_.writeByte(address, mode1, awakeMode | sleep);
            bus_.writeByte(address, prescale, prescale50Hz);
        } else if ((mode & (autoIncrement | sleep | restart)) == autoIncrement) {
            return;
        }

        bus_.writeByte(address, mode1, awakeMode);
        std::this_thread::sleep_for(1ms);
        if (bus_.readByte(address, mode1) & restart) {
            bus_.writeByte(address, mode1, awakeMode | restart);
        }
    }
};
#endif

template <typename WriteServo>
void writePose(const Leg& leg, const Angles& angles, const WriteServo& writeServo)
{
    for (std::size_t joint = 0; joint < angles.size(); ++joint) {
        const int channel = leg.channels[joint];
        writeServo(channel / 16, channel % 16, angles[joint]);
    }
}

template <typename Legs, typename Motion>
void withServoOutput(const Legs& selectedLegs, bool dryRun, const Motion& play)
{
    if (dryRun) {
        play([](int controller, int channel, int degrees) {
            std::cout << "0x" << std::hex << static_cast<int>(controllerAddresses[controller]) << std::dec
                      << " Kanal " << channel << " -> " << degrees << " Grad\n";
        });
        return;
    }

#if defined(SPIDEY_HAS_I2C)
    ServoBus servos;
    for (const Leg& leg : selectedLegs) {
        for (int channel : leg.channels) {
            servos.prepareController(channel / 16);
        }
    }
    play([&](int controller, int channel, int degrees) {
        servos.setAngle(controller, channel, degrees);
    });
#else
    (void)selectedLegs;
    throw std::runtime_error("Hardwarebetrieb braucht Linux. Verwende hier --dry-run.");
#endif
}

template <typename WriteServo>
void transferTripod(bool swingFirst, double fromMm, double toMm, bool dryRun,
                    const WriteServo& writeServo)
{
    for (int frame = 1; frame <= framesPerTransfer; ++frame) {
        const double t = static_cast<double>(frame) / framesPerTransfer;
        const double eased = t * t * (3.0 - 2.0 * t);
        const double forward = fromMm + (toMm - fromMm) * eased;
        const double height = liftMm * 16.0 * t * t * (1.0 - t) * (1.0 - t);
        for (const Leg& leg : legs) {
            const bool swings = leg.firstTripod == swingFirst;
            writePose(leg, footAngles(leg, swings ? forward : -forward, swings ? height : 0.0), writeServo);
        }
        if (!dryRun) {
            std::this_thread::sleep_for(50ms);
        }
    }
}
}  // namespace

void moveLeg(int legNumber, bool dryRun)
{
    if (legNumber < 1 || legNumber > static_cast<int>(legs.size())) {
        throw std::invalid_argument("Die Beinnummer muss zwischen 1 und 6 liegen.");
    }
    const Leg& leg = legs[legNumber - 1];
    withServoOutput(std::array{leg}, dryRun, [&](const auto& writeServo) {
        for (Angles pose : motion) {
            if (leg.mirrored) {
                for (int& angle : pose) {
                    angle = 180 - angle;
                }
            }
            writePose(leg, pose, writeServo);
            if (!dryRun) {
                std::this_thread::sleep_for(500ms);
            }
        }
    });
}

void walkForward(int stepCount, bool dryRun)
{
    if (stepCount < 1 || stepCount > 100) {
        throw std::invalid_argument("Die Schrittzahl muss zwischen 1 und 100 liegen.");
    }

    withServoOutput(legs, dryRun, [&](const auto& writeServo) {
        for (const Leg& leg : legs) {
            writePose(leg, footAngles(leg, 0.0, 0.0), writeServo);
        }
        if (!dryRun) {
            std::this_thread::sleep_for(700ms);
        }

        transferTripod(true, 0.0, halfStrideMm, dryRun, writeServo);
        bool swingFirst = false;
        for (int step = 0; step < stepCount; ++step) {
            transferTripod(swingFirst, -halfStrideMm, halfStrideMm, dryRun, writeServo);
            swingFirst = !swingFirst;
        }
        transferTripod(swingFirst, -halfStrideMm, 0.0, dryRun, writeServo);
    });
}
