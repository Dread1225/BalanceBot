#include "MPU6050.h"
#include "Config.h"

#include <Wire.h>

//=====================================================
// MPU6050 Registers
//=====================================================

constexpr uint8_t REG_PWR_MGMT_1 = 0x6B;
constexpr uint8_t REG_WHO_AM_I   = 0x75;

// Accelerometer
constexpr uint8_t REG_ACCEL_XOUT_H = 0x3B;
constexpr uint8_t REG_ACCEL_YOUT_H = 0x3D;
constexpr uint8_t REG_ACCEL_ZOUT_H = 0x3F;


// Gyroscope
constexpr uint8_t REG_GYRO_XOUT_H = 0x43;
constexpr uint8_t REG_GYRO_YOUT_H = 0x45;
constexpr uint8_t REG_GYRO_ZOUT_H = 0x47;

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
// Update sensor data
//=====================================================

void MPU6050::update()
{
    accelX = readWord(REG_ACCEL_XOUT_H);
    accelY = readWord(REG_ACCEL_YOUT_H);
    accelZ = readWord(REG_ACCEL_ZOUT_H);


    gyroX = readWord(REG_GYRO_XOUT_H);
    gyroY = readWord(REG_GYRO_YOUT_H);
    gyroZ = readWord(REG_GYRO_ZOUT_H);


    angle = calculateAngle();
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

//=====================================================
// Read 16-bit value
//=====================================================

int16_t MPU6050::readWord(uint8_t reg)
{
    Wire.beginTransmission(MPU6050_ADDRESS);

    Wire.write(reg);

    if (Wire.endTransmission(false) != 0)
        return 0;


    if (Wire.requestFrom(MPU6050_ADDRESS, (uint8_t)2) != 2)
        return 0;


    uint8_t high = Wire.read();
    uint8_t low  = Wire.read();


    return (int16_t)((high << 8) | low);
}

//=====================================================
// Calculate angle from accelerometer
//=====================================================

float MPU6050::calculateAngle()
{
    float angle = atan2(accelX, accelZ) * 180.0 / PI;

    return -angle;
}
//=====================================================
// Getters
//=====================================================

float MPU6050::getAngle()
{
    return angle;
}


float MPU6050::getAccelX()
{
    return accelX;
}


float MPU6050::getAccelY()
{
    return accelY;
}


float MPU6050::getAccelZ()
{
    return accelZ;
}


float MPU6050::getGyroX()
{
    return gyroX;
}


float MPU6050::getGyroY()
{
    return gyroY;
}


float MPU6050::getGyroZ()
{
    return gyroZ;
}
