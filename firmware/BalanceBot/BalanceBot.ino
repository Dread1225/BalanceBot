#include "Config.h"
#include "MPU6050.h"

MPU6050 imu;

void setup()
{
    Serial.begin(115200);

    delay(1000);

    Serial.println();
    Serial.println("======================================");
    Serial.println("        BalanceBot v0.1.0");
    Serial.println("======================================");

    if (!imu.begin())
    {
        Serial.println();
        Serial.println("MPU6050 initialization failed.");

        while (true);
    }

    Serial.println();
    Serial.println("MPU6050 initialized.");
}

void loop()
{
    imu.update();

    Serial.print("Angle: ");
    Serial.print(imu.getAngle());

    Serial.print(" | Accel Y: ");
    Serial.print(imu.getAccelY());

    Serial.print(" | Accel Z: ");
    Serial.print(imu.getAccelZ());

    Serial.print(" | Gyro X: ");
    Serial.println(imu.getGyroX());


    delay(100);
}