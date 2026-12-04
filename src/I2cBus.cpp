#include "I2cBus.h"

#include <cerrno>
#include <fcntl.h>
#include <linux/i2c-dev.h>
#include <string>
#include <sys/ioctl.h>
#include <system_error>
#include <unistd.h>

extern "C" {
#include <i2c/smbus.h>
}

I2cBus::I2cBus(int busNumber)
{
    const std::string path = "/dev/i2c-" + std::to_string(busNumber);
    fd_ = ::open(path.c_str(), O_RDWR | O_CLOEXEC);
    if (fd_ < 0) {
        throw std::system_error(errno, std::generic_category(), path);
    }
}

I2cBus::~I2cBus()
{
    ::close(fd_);
}

void I2cBus::selectAddress(std::uint8_t address)
{
    if (selectedAddress_ == address) {
        return;
    }
    if (::ioctl(fd_, I2C_SLAVE, static_cast<unsigned long>(address)) < 0) {
        throw std::system_error(errno, std::generic_category(), "I2C-Adresse auswaehlen");
    }
    selectedAddress_ = address;
}

std::uint8_t I2cBus::readByte(std::uint8_t address, std::uint8_t reg)
{
    selectAddress(address);
    const int result = i2c_smbus_read_byte_data(fd_, reg);
    if (result < 0) {
        throw std::system_error(-result, std::generic_category(), "I2C-Register lesen");
    }
    return static_cast<std::uint8_t>(result);
}

void I2cBus::writeByte(std::uint8_t address, std::uint8_t reg, std::uint8_t value)
{
    selectAddress(address);
    const int result = i2c_smbus_write_byte_data(fd_, reg, value);
    if (result < 0) {
        throw std::system_error(-result, std::generic_category(), "I2C-Register schreiben");
    }
}

void I2cBus::writeBlock(std::uint8_t address, std::uint8_t reg,
                        const std::array<std::uint8_t, 4>& data)
{
    selectAddress(address);
    const int result = i2c_smbus_write_i2c_block_data(
        fd_, reg, static_cast<std::uint8_t>(data.size()), data.data());
    if (result < 0) {
        throw std::system_error(-result, std::generic_category(), "I2C-PWM-Register schreiben");
    }
}
