#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>
#include <Wire.h>

//=====================================================
// I2C
//=====================================================

constexpr uint8_t SDA_PIN = 8;
constexpr uint8_t SCL_PIN = 9;

constexpr uint32_t I2C_CLOCK = 400000;

//=====================================================
// MPU6050
//=====================================================

constexpr uint8_t MPU6050_ADDRESS = 0x68;

//=====================================================
// Control Loop
//=====================================================

constexpr float LOOP_FREQUENCY = 500.0f;
constexpr float DT = 1.0f / LOOP_FREQUENCY;

#endif