cmake_minimum_required(VERSION 3.22)
project(SkyKeys VERSION 0.1.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 8.0.4 GIT_SHALLOW TRUE)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(SkyKeys
    PRODUCT_NAME "SKY KEYS Dj Tony"
    COMPANY_NAME "Dj Tony"
    PLUGIN_MANUFACTURER_CODE Djtn
    PLUGIN_CODE Skky
    FORMATS VST3 Standalone
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    VST3_CATEGORIES Instrument Sampler
    COPY_PLUGIN_AFTER_BUILD FALSE)

target_sources(SkyKeys PRIVATE
    Source/PluginProcessor.cpp Source/PluginEditor.cpp Source/SamplerEngine.cpp
    Source/VoiceManager.cpp Source/SampleManager.cpp Source/EffectsEngine.cpp
    Source/PresetManager.cpp Source/StateManager.cpp Source/BrowserComponent.cpp)

target_compile_definitions(SkyKeys PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
if(MSVC)
  target_compile_options(SkyKeys PRIVATE /utf-8)
endif()

target_link_libraries(SkyKeys
    PRIVATE juce::juce_audio_utils juce::juce_dsp
    PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_lto_flags juce::juce_recommended_warning_flags)
