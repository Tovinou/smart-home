#include "test_common.h"
#include "DataProcessor.h"
#include "SensorManager.h"

static DataProcessor dataProcessor;

void test_data_processing() {
    print_test_header("Data Processing Test");
    
    // Test initialization
    bool init_result = dataProcessor.init();
    TEST_ASSERT_TRUE_MESSAGE(init_result, "Data processor initialization failed");
    
    if (init_result) {
        // Create mock sensor data
        SensorData mockSensorData = {
            .temperature = 25.5f,
            .humidity = 45.0f,
            .pressure = 1013.25f,
            .lightIntensity = 500.0f,
            .timestamp = millis(),
            .valid = true
        };
        
        // Test data processing
        ProcessedData processedData;
        bool process_result = dataProcessor.processReading(&mockSensorData, &processedData);
        TEST_ASSERT_TRUE_MESSAGE(process_result, "Data processing failed");
        
        // Verify processed data
        TEST_ASSERT_EQUAL_MESSAGE(DATA_QUALITY_GOOD, processedData.quality, "Data quality assessment failed");
        TEST_ASSERT_FALSE_MESSAGE(processedData.threshold_violated, "Unexpected threshold violation");
        
        // Test data storage
        bool store_result = dataProcessor.storeReading(&processedData);
        TEST_ASSERT_TRUE_MESSAGE(store_result, "Data storage failed");
        
        // Test data retrieval
        ProcessedData retrievedData;
        bool retrieve_result = dataProcessor.getLatestReading(&retrievedData);
        TEST_ASSERT_TRUE_MESSAGE(retrieve_result, "Data retrieval failed");
        
        // Test statistics
        DataStatistics stats;
        bool stats_result = dataProcessor.getStatistics(&stats);
        TEST_ASSERT_TRUE_MESSAGE(stats_result, "Statistics calculation failed");
        TEST_ASSERT_GREATER_THAN_MESSAGE(0, stats.sample_count, "Sample count should be greater than 0");
        
        // Test threshold configuration
        ThresholdConfig thresholds;
        bool get_thresh_result = dataProcessor.getThresholds(&thresholds);
        TEST_ASSERT_TRUE_MESSAGE(get_thresh_result, "Failed to get thresholds");
        
        // Modify thresholds
        thresholds.temp_max = 30.0f;
        bool set_thresh_result = dataProcessor.setThresholds(&thresholds);
        TEST_ASSERT_TRUE_MESSAGE(set_thresh_result, "Failed to set thresholds");
        
        Serial.printf("Data Processing Test Results - Quality: %d, Samples: %lu\n", 
                     processedData.quality, stats.sample_count);
    }
    
    dataProcessor.deinit();
    print_test_result("Data Processing", init_result);
}
