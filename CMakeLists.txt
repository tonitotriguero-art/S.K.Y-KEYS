cmake_minimum_required(VERSION 3.22)
project(SKY_KEYS_Dj_Tony VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set JUCE_DIR to your JUCE checkout, or pass -DJUCE_DIR=...
if(NOT DEFINED JUCE_DIR)
    message(FATAL_ERROR "Set JUCE_DIR to the folder containing JUCEConfig.cmake")
endif()
find_package(JUCE CONFIG REQUIRED)

juce_add_plugin(SKY_KEYS_Dj_Tony
    COMPANY_NAME "Dj Tony"
    BUNDLE_ID "com.djtony.skykeys"
    PLUGIN_MANUFACTURER_CODE DjTy
    PLUGIN_CODE SkyK
    FORMATS VST3 Standalone
    PRODUCT_NAME "SKY KEYS Dj Tony"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
)

juce_generate_juce_header(SKY_KEYS_Dj_Tony)

target_sources(SKY_KEYS_Dj_Tony PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
)

target_compile_definitions(SKY_KEYS_Dj_Tony PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(SKY_KEYS_Dj_Tony PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC juce::juce_recommended_config_flags
           juce::juce_recommended_lto_flags
           juce::juce_recommended_warning_flags
)
