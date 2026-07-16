#ifndef MPU6050_H
#define MPU6050_H

#include <Arduino.h>

class MPU6050
{
public:

    bool begin();

private:

    bool writeRegister(uint8_t reg, uint8_t value);

    bool readRegister(uint8_t reg, uint8_t &value);

};

#endif