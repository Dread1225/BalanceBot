#ifndef MPU6050_H
#define MPU6050_H

#include <Arduino.h>


class MPU6050
{
public:

    bool begin();

    void update();


    float getAngle();

    float getAccelX();
    float getAccelY();
    float getAccelZ();


    float getGyroX();
    float getGyroY();
    float getGyroZ();


private:

    bool writeRegister(uint8_t reg, uint8_t value);

    bool readRegister(uint8_t reg, uint8_t &value);


    int16_t readWord(uint8_t reg);


    float calculateAngle();


    // Raw sensor data

    int16_t accelX = 0;
    int16_t accelY = 0;
    int16_t accelZ = 0;


    int16_t gyroX = 0;
    int16_t gyroY = 0;
    int16_t gyroZ = 0;


    float angle = 0.0f;

};


#endif