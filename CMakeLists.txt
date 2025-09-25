# Minimum setup to build a MIDI-only VST3/AU that blocks NoteOn when a toggle is enabled

cmake_minimum_required(VERSION 3.15)
project(MidiNoteOnBlocker VERSION 0.0.1)

# Point this to your JUCE directory (or pass -D JUCE_DIR=... at configure time)
# set(JUCE_DIR "/path/to/JUCE")

add_subdirectory(${JUCE_DIR} JUCE)

juce_add_plugin(MidiNoteOnBlocker
    COMPANY_NAME "Emahub"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT TRUE
    IS_MIDI_EFFECT TRUE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE EMAH
    PLUGIN_CODE Mnob
    FORMATS VST3 AU
    PRODUCT_NAME "MIDI NoteOn Blocker")

juce_generate_juce_header(MidiNoteOnBlocker)

target_sources(MidiNoteOnBlocker PRIVATE
    Source/PluginProcessor.h
    Source/PluginProcessor.cpp
    Source/PluginEditor.h
    Source/PluginEditor.cpp)

# If you use C++20, set here. JUCE defaults to 17 in many setups.
set_target_properties(MidiNoteOnBlocker PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED YES)

# Add recommended warnings
if (MSVC)
  target_compile_options(MidiNoteOnBlocker PRIVATE /W4 /permissive-)
else()
  target_compile_options(MidiNoteOnBlocker PRIVATE -Wall -Wextra -Wpedantic)
endif()

# JUCE modules you need
target_link_libraries(MidiNoteOnBlocker PRIVATE
    juce::juce_audio_utils
    juce::juce_audio_processors
    juce::juce_audio_basics
    juce::juce_gui_basics
    juce::juce_gui_extra)