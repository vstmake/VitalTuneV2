cmake_minimum_required(VERSION 3.22)
project(VitalTune VERSION 1.0.0 LANGUAGES C CXX)

# JUCE is fetched as a git submodule (see README).
add_subdirectory(JUCE)
juce_add_binary_data(VitalTuneAssets SOURCES Assets/note-ring-reference.jpg)
juce_add_plugin(VitalTune
    COMPANY_NAME "VitalTune"
    PLUGIN_NAME "VitalTune"
    DESCRIPTION "Experimental monophonic pitch correction"
    IS_SYNTH FALSE NEEDS_MIDI_INPUT FALSE NEEDS_MIDI_OUTPUT FALSE IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD FALSE COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE Vtln PLUGIN_CODE Vt03
    FORMATS VST3 Standalone)
juce_generate_juce_header(VitalTune)
target_sources(VitalTune PRIVATE Source/PluginProcessor.cpp Source/PluginEditor.cpp)
target_compile_features(VitalTune PRIVATE cxx_std_17)
target_link_libraries(VitalTune PRIVATE juce::juce_audio_utils juce::juce_dsp VitalTuneAssets)
target_compile_definitions(VitalTune PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
