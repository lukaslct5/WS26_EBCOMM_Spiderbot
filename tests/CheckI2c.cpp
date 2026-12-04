#include "I2cBus.h"
#include "LegControl.h"

#include <array>
#include <cerrno>
#include <cstdint>
#include <iostream>
#include <map>
#include <stdexcept>
#include <system_error>
#include <tuple>
#include <vector>

namespace {
using Bytes = std::array<std::uint8_t, 4>;
using PwmWrite = std::tuple<int, int, Bytes>;
using RegisterWrite = std::tuple<int, int, int>;

std::map<int, std::array<std::uint8_t, 256>> registers;
std::vector<PwmWrite> pwmWrites;
std::vector<RegisterWrite> registerWrites;
int unavailableAddress = -1;
bool rejectPwm = false;
bool busOpen = false;

void check(bool condition, const char* message)
{
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void reset()
{
    check(!busOpen, "I2C-Bus wurde nicht geschlossen");
    registers = {{0x41, {}}, {0x40, {}}};
    registers.at(0x41)[0x00] = 1;    // ALLCALL aktiv, Standardfrequenz
    registers.at(0x41)[0xFE] = 30;
    registers.at(0x40)[0x00] = 0x21; // Schon wach, Auto-Increment aktiv
    registers.at(0x40)[0xFE] = 121;
    pwmWrites.clear();
    registerWrites.clear();
    unavailableAddress = -1;
    rejectPwm = false;
}

void expectCommands(const std::array<int, 3>& addresses,
                    const std::array<int, 3>& registerOffsets,
                    const std::array<int, 15>& ticks)
{
    check(pwmWrites.size() == ticks.size(), "Fuenf Positionen mit je drei PWM-Transfers erwartet");
    for (std::size_t index = 0; index < ticks.size(); ++index) {
        const auto joint = index % 3;
        const Bytes bytes{0, 0, static_cast<std::uint8_t>(ticks[index] & 0xFF),
                          static_cast<std::uint8_t>(ticks[index] >> 8)};
        check(pwmWrites[index] == PwmWrite{addresses[joint], registerOffsets[joint], bytes},
              "Falsche Controlleradresse, Registeradresse oder Pulsbreite");
    }
}

void expectI2cFailure(int leg, int error)
{
    try {
        moveLeg(leg);
    } catch (const std::system_error& failure) {
        check(failure.code().value() == error, "I2C-Fehlercode wurde veraendert");
        check(!busOpen, "I2C-Bus blieb nach Fehler offen");
        return;
    }
    throw std::runtime_error("I2C-Fehler wurde nicht weitergegeben");
}
}

// Link the real controller logic against a simulated I2C bus for this executable.
I2cBus::I2cBus(int busNumber)
{
    check(busNumber == 1 && !busOpen, "Falscher I2C-Bus");
    busOpen = true;
}

I2cBus::~I2cBus() { busOpen = false; }

std::uint8_t I2cBus::readByte(std::uint8_t address, std::uint8_t reg)
{
    if (address == unavailableAddress) {
        throw std::system_error(ENXIO, std::generic_category(), "Controller fehlt");
    }
    return registers.at(address)[reg];
}

void I2cBus::writeByte(std::uint8_t address, std::uint8_t reg, std::uint8_t value)
{
    auto& controller = registers.at(address);
    check(reg != 0xFE || (controller[0x00] & 0x10), "Prescaler geschrieben, waehrend Controller wach");
    registerWrites.emplace_back(address, reg, value);
    controller[reg] = value;
}

void I2cBus::writeBlock(std::uint8_t address, std::uint8_t reg, const Bytes& data)
{
    if (rejectPwm) {
        throw std::system_error(EIO, std::generic_category(), "PWM-Transfer fehlgeschlagen");
    }
    const auto& controller = registers.at(address);
    check((controller[0x00] & 0x30) == 0x20 && controller[0xFE] == 121,
          "PWM-Transfer vor der Konfiguration fuer 50 Hz");
    pwmWrites.emplace_back(address, reg, data);
}

int main()
{
    try {
        reset();
        moveLeg(3);
        expectCommands({0x41, 0x41, 0x40}, {0x2A, 0x26, 0x42},
                       {307, 459, 366, 307, 427, 361, 284, 427, 361,
                        329, 427, 361, 307, 459, 366});
        check(registerWrites == std::vector<RegisterWrite>{
                  {0x41, 0x00, 0x31}, {0x41, 0xFE, 121}, {0x41, 0x00, 0x21}},
              "Unerwartete Konfiguration der beiden Controller");

        reset();
        moveLeg(4);
        expectCommands({0x40, 0x40, 0x40}, {0x06, 0x0A, 0x0E},
                       {307, 154, 247, 307, 186, 252, 329, 186, 252,
                        284, 186, 252, 307, 154, 247});
        check(registerWrites.empty(), "Aktiver 50-Hz-Controller wurde umkonfiguriert");

        reset();
        unavailableAddress = 0x40;
        expectI2cFailure(3, ENXIO);
        check(pwmWrites.empty(), "Bein wurde bewegt, obwohl sein zweiter Controller fehlt");

        reset();
        rejectPwm = true;
        expectI2cFailure(4, EIO);
        check(pwmWrites.empty(), "Fehlerhafter PWM-Transfer wurde als erfolgreich erfasst");
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
