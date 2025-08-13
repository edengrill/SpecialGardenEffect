cmake_minimum_required(VERSION 3.15)

project(TestSignals VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/../JUCE JUCE)

juce_add_console_app(GenerateSweep
    PRODUCT_NAME "GenerateSweep"
)

target_sources(GenerateSweep
    PRIVATE
        generate_sweep.cpp
)

target_compile_definitions(GenerateSweep
    PRIVATE
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
)

target_link_libraries(GenerateSweep
    PRIVATE
        juce::juce_audio_utils
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags
)