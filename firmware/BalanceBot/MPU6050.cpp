#include "MPU6050.h"
#include "Config.h"

#include <Wire.h>

//=====================================================
// MPU6050 Registers
//=====================================================

constexpr uint8_t REG_PWR_MGMT_1 = 0x6B;
constexpr uint8_t REG_WHO_AM_I   = 0x75;

//=====================================================
// Initialize MPU6050
//=====================================================

bool MPU6050::begin()
{
    Wire.begin(SDA_PIN, SCL_PIN);
    Wire.setClock(I2C_CLOCK);

    uint8_t whoAmI = 0;

    if (!readRegister(REG_WHO_AM_I, whoAmI))
    {
        Serial.println("Unable to communicate with MPU6050.");
        return false;
    }

    Serial.print("WHO_AM_I = 0x");
    Serial.println(whoAmI, HEX);

    if (whoAmI != 0x68)
    {
        Serial.println("Invalid MPU6050 ID.");
        return false;
    }

    // Wake up MPU6050
    if (!writeRegister(REG_PWR_MGMT_1, 0x00))
    {
        Serial.println("Unable to wake up MPU6050.");
        return false;
    }

    delay(100);

    return true;
}

//=====================================================
// Write Register
//=====================================================

bool MPU6050::writeRegister(uint8_t reg, uint8_t value)
{
    Wire.beginTransmission(MPU6050_ADDRESS);

    Wire.write(reg);
    Wire.write(value);

    return (Wire.endTransmission() == 0);
}

//=====================================================
// Read Register
//=====================================================

bool MPU6050::readRegister(uint8_t reg, uint8_t &value)
{
    Wire.beginTransmission(MPU6050_ADDRESS);

    Wire.write(reg);

    if (Wire.endTransmission(false) != 0)
        return false;

    if (Wire.requestFrom(MPU6050_ADDRESS, (uint8_t)1) != 1)
        return false;

    value = Wire.read();

    return true;
}