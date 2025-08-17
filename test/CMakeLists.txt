# Test CMakeLists.txt for Smart Environment Monitor
cmake_minimum_required(VERSION 3.16)

# Include the main project
include($ENV{IDF_PATH}/tools/cmake/project.cmake)

# Set component directories
set(EXTRA_COMPONENT_DIRS "../main" "../components")

# Define the project
project(smart_env_monitor_test)

# Add Unity test framework
idf_component_register(
    SRCS "test_main.c"
         "test_bme280.c"
         "test_bh1750.c"
         "test_data_processor.c"
         "test_connectivity.c"
         "test_power_manager.c"
         "test_integration.c"
    INCLUDE_DIRS "." "include"
    REQUIRES unity main
)
