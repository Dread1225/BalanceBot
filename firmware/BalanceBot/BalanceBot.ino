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

}