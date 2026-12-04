#include "LegControl.h"

#include <array>
#include <chrono>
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
};

// Numbering and channel assignments from Spider/Spider.md and the servo demo.
constexpr std::array<Leg, 6> legs{{
    {{15, 14, 13}, false},
    {{12, 11, 10}, false},
    {{9, 8, 31}, false},  // The outer servo sits on the other controller.
    {{16, 17, 18}, true},
    {{19, 20, 21}, true},
    {{22, 23, 27}, true},
}};

constexpr std::array<std::uint8_t, 2> controllerAddresses{0x41, 0x40};

// Rounded servo angles from the idle and raised positions in SpiderTest/LegTest.cpp.
constexpr Angles idle{90, 157, 116};
constexpr Angles raised{90, 143, 114};
constexpr std::array<Angles, 5> motion{{
    idle, raised, {80, raised[1], raised[2]}, {100, raised[1], raised[2]}, idle
}};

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
void playMotion(const Leg& leg, bool dryRun, WriteServo writeServo)
{
    for (const Angles& pose : motion) {
        for (std::size_t joint = 0; joint < pose.size(); ++joint) {
            const int channel = leg.channels[joint];
            const int degrees = leg.mirrored ? 180 - pose[joint] : pose[joint];
            writeServo(channel / 16, channel % 16, degrees);
        }
        if (!dryRun) {
            std::this_thread::sleep_for(500ms);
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

    if (dryRun) {
        playMotion(leg, true, [](int controller, int channel, int degrees) {
            std::cout << "0x" << std::hex << static_cast<int>(controllerAddresses[controller]) << std::dec
                      << " Kanal " << channel << " -> " << degrees << " Grad\n";
        });
        return;
    }

#if defined(SPIDEY_HAS_I2C)
    ServoBus servos;
    for (int channel : leg.channels) {
        servos.prepareController(channel / 16);
    }
    playMotion(leg, false, [&](int controller, int channel, int degrees) {
        servos.setAngle(controller, channel, degrees);
    });
#else
    throw std::runtime_error("Hardwarebetrieb braucht Linux. Verwende hier --dry-run.");
#endif
}
