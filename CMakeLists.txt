cmake_minimum_required(VERSION 3.22)

project(Recenter VERSION 1.0.0)

# Se non hai JUCE già installato, scommenta il blocco FetchContent qui sotto
# (scarica JUCE automaticamente da GitHub durante il primo build)
include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        7.0.12
)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(Recenter
    COMPANY_NAME "DIY"
    PLUGIN_MANUFACTURER_CODE Dyol
    PLUGIN_CODE Rctr
    FORMATS VST3
    PRODUCT_NAME "Recenter"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    VST3_CATEGORIES "Fx" "Spatial"
)

target_sources(Recenter PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
)

target_compile_definitions(Recenter PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(Recenter PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
