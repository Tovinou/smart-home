#ifndef BME280_SENSOR_H
#define BME280_SENSOR_H

#include <Arduino.h>
#include <Adafruit_BME280.h>
#include <Adafruit_Sensor.h>

class BME280_Sensor {
private:
    Adafruit_BME280 bme;
    bool initialized;
    
public:
    BME280_Sensor();
    bool init();
    bool readTemperature(float* temperature);
    bool readHumidity(float* humidity);
    bool readPressure(float* pressure);
    bool readAllData(float* temperature, float* humidity, float* pressure);
    void powerDown();
    void powerUp();
    bool isInitialized() const { return initialized; }
};

#endif
