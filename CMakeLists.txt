cmake_minimum_required(VERSION 3.15)
project(Audio2MidiPoly VERSION 1.0.0)

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 7.0.12
)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(Audio2MidiPoly
    COMPANY_NAME "CustomAudio"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT TRUE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE Manu
    PLUGIN_CODE A2mp
    FORMATS VST3
    PRODUCT_NAME "Audio2MidiPoly"
)

juce_generate_juce_header(Audio2MidiPoly)

target_sources(Audio2MidiPoly PRIVATE
    PluginProcessor.cpp
    PluginEditor.cpp
)

target_compile_definitions(Audio2MidiPoly PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(Audio2MidiPoly PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
)
