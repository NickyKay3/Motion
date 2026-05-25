cmake_minimum_required(VERSION 3.22)

project(MOTION VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

include(FetchContent)

FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
)

FetchContent_MakeAvailable(JUCE)

juce_add_plugin(MOTION
    COMPANY_NAME "COOLKALMCOLLECTIVE"
    BUNDLE_ID com.coolkalmcollective.motion
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE CkCc
    PLUGIN_CODE Mot1
    FORMATS VST3 Standalone
    PRODUCT_NAME "MOTION"
)

juce_generate_juce_header(MOTION)

target_sources(MOTION
    PRIVATE
        Source/MotionEngine.cpp
        Source/MotionEngine.h
        Source/MotionParameters.h
        Source/PluginEditor.cpp
        Source/PluginEditor.h
        Source/PluginProcessor.cpp
        Source/PluginProcessor.h
        Source/UI/MotionControls.cpp
        Source/UI/MotionControls.h
        Source/UI/MotionStyle.h
)

target_compile_definitions(MOTION
    PRIVATE
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
)

target_link_libraries(MOTION
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
