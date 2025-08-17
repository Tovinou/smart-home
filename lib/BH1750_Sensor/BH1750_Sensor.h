#ifndef BH1750_SENSOR_H
#define BH1750_SENSOR_H

#include <Arduino.h>
#include <BH1750.h>

class BH1750_Sensor {
private:
    BH1750 lightMeter;
    bool initialized;
    
public:
    BH1750_Sensor();
    bool init();
    bool readLight(float* lightIntensity);
    void powerDown();
    void powerUp();
    bool setMode(uint8_t mode);
    bool isInitialized() const { return initialized; }
};

#endif
