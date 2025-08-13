cmake_minimum_required(VERSION 3.15)

project(SpectralLens VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(/Users/edengrill/JUCE JUCE)

juce_add_plugin(SpectralLens
    VERSION 1.0.0
    COMPANY_NAME "YourCompany"
    BUNDLE_ID "com.yourcompany.SpectralLensWarp"
    PLUGIN_MANUFACTURER_CODE "Ymfg"
    PLUGIN_CODE "Spln"
    FORMATS AU VST3
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    VST3_CATEGORIES "Fx"
    AU_MAIN_TYPE "kAudioUnitType_Effect"
    COPY_PLUGIN_AFTER_BUILD TRUE
    VST3_AUTO_MANIFEST TRUE
    HARDENED_RUNTIME_ENABLED TRUE # Required for macOS codesigning
    PRODUCT_NAME "SpectralLens Warp"
)

juce_generate_juce_header(SpectralLens)

target_sources(SpectralLens
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
        Source/PerlinNoise.h
)

target_compile_definitions(SpectralLens
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_SILENCE_UNSPECIFIED_LEGACY_PLUGIN_FORMATS_WARNING=1
)

target_link_libraries(SpectralLens
    PRIVATE
        juce::juce_audio_utils
        juce::juce_audio_processors
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)