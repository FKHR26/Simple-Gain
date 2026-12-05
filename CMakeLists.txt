
cmake_minimum_required(VERSION 3.22)

project(SimpleGainPlugin
    VERSION 1.0.0
    LANGUAGES C CXX
)

# JUCE framework
add_subdirectory(JUCE)

# Plugin configuration
juce_add_plugin(SimpleGainPlugin
    COMPANY_NAME "FKHR26"

    PLUGIN_MANUFACTURER_CODE ExAu
    PLUGIN_CODE Gai1

    FORMATS VST3 Standalone

    PRODUCT_NAME "Simple Gain"

    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE

    EDITOR_WANTS_KEYBOARD_FOCUS FALSE

    COPY_PLUGIN_AFTER_BUILD FALSE

    NEEDS_WEB_BROWSER FALSE
    NEEDS_CURL FALSE
)

# Source files
target_sources(SimpleGainPlugin
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
)

# C++20
target_compile_features(SimpleGainPlugin
    PUBLIC
        cxx_std_20
)

# Compile definitions
target_compile_definitions(SimpleGainPlugin
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

# JUCE modules
target_link_libraries(SimpleGainPlugin
    PRIVATE
        juce::juce_audio_utils

    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
