#pragma once

#include <array>
#include <cstdint>

class I2cBus {
public:
    explicit I2cBus(int busNumber);
    ~I2cBus();

    I2cBus(const I2cBus&) = delete;
    I2cBus& operator=(const I2cBus&) = delete;

    std::uint8_t readByte(std::uint8_t address, std::uint8_t reg);
    void writeByte(std::uint8_t address, std::uint8_t reg, std::uint8_t value);
    void writeBlock(std::uint8_t address, std::uint8_t reg,
                    const std::array<std::uint8_t, 4>& data);

private:
    void selectAddress(std::uint8_t address);

    int fd_ = -1;
    int selectedAddress_ = -1;
};
