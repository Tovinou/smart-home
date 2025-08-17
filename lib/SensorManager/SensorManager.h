#ifndef SENSOR_MANAGER_H
#define SENSOR_MANAGER_H

#include <Arduino.h>
#include "BME280_Sensor.h"
#include "BH1750_Sensor.h"

struct SensorData {
    float temperature;
    float humidity;
    float pressure;
    float lightIntensity;
    unsigned long timestamp;
    bool valid;
};

class SensorManager {
private:
    BME280_Sensor bme280;
    BH1750_Sensor bh1750;
    bool initialized;
    
public:
    SensorManager();
    bool init();
    bool readAllSensors(SensorData* data);
    void powerDownSensors();
    void powerUpSensors();
    bool isInitialized() const { return initialized; }
};

#endif
