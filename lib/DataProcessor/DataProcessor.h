#ifndef DATA_PROCESSOR_H
#define DATA_PROCESSOR_H

#include <Arduino.h>
#include <Preferences.h>
#include "SensorManager.h"

#define MAX_STORED_READINGS 100
#define DATA_VALIDATION_WINDOW 5

enum DataQuality {
    DATA_QUALITY_GOOD = 0,
    DATA_QUALITY_SUSPECT = 1,
    DATA_QUALITY_BAD = 2
};

struct ThresholdConfig {
    float temp_min;
    float temp_max;
    float humidity_min;
    float humidity_max;
    float pressure_min;
    float pressure_max;
    float light_min;
    float light_max;
};

struct ProcessedData {
    SensorData raw_data;
    float filtered_temperature;
    float filtered_humidity;
    float filtered_pressure;
    float filtered_light;
    unsigned long timestamp;
    DataQuality quality;
    bool threshold_violated;
};

struct DataStatistics {
    uint32_t sample_count;
    float min_temp, max_temp, avg_temp;
    float min_humidity, max_humidity, avg_humidity;
    float min_pressure, max_pressure, avg_pressure;
    float min_light, max_light, avg_light;
};

class DataProcessor {
private:
    ProcessedData stored_readings[MAX_STORED_READINGS];
    uint32_t storage_index;
    uint32_t total_readings;
    bool storage_full;
    
    ThresholdConfig current_thresholds;
    Preferences preferences;
    
    // Moving average filters
    float temp_filter_buffer[DATA_VALIDATION_WINDOW];
    float humidity_filter_buffer[DATA_VALIDATION_WINDOW];
    float pressure_filter_buffer[DATA_VALIDATION_WINDOW];
    float light_filter_buffer[DATA_VALIDATION_WINDOW];
    uint8_t filter_index;
    bool filters_initialized;
    
    // Private methods
    bool validateSensorData(const SensorData* data);
    float applyMovingAverageFilter(float new_value, float* buffer);
    DataQuality assessDataQuality(const SensorData* data);
    bool loadThresholdsFromNVS();
    bool saveThresholdsToNVS();
    
public:
    DataProcessor();
    bool init();
    void deinit();
    bool processReading(const SensorData* raw_data, ProcessedData* processed_data);
    bool storeReading(const ProcessedData* data);
    bool getLatestReading(ProcessedData* data);
    bool getStatistics(DataStatistics* stats);
    bool setThresholds(const ThresholdConfig* thresholds);
    bool getThresholds(ThresholdConfig* thresholds);
    bool clearStorage();
    bool isThresholdViolated(const ProcessedData* data);
    bool exportData(String& csvData);
};

#endif
