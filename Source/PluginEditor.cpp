// ================================
// Source/PluginEditor.cpp
// ================================
#include "PluginEditor.h"

MidiNoteOnBlockerAudioProcessorEditor::MidiNoteOnBlockerAudioProcessorEditor (MidiNoteOnBlockerAudioProcessor& p)
  : juce::AudioProcessorEditor (&p), processor (p)
{
    setSize (260, 100);

    addAndMakeVisible (blockToggle);
    blockToggleAttachment = std::make_unique<ButtonAttachment>(processor.apvts, "blockNoteOn", blockToggle);
}

void MidiNoteOnBlockerAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colours::darkgrey);
    g.setColour (juce::Colours::white);
    g.setFont (16.0f);
    g.drawFittedText ("MIDI NoteOn Blocker", getLocalBounds().reduced(10), juce::Justification::centredTop, 1);
}

void MidiNoteOnBlockerAudioProcessorEditor::resized()
{
    blockToggle.setBounds (20, 50, getWidth()-40, 24);
}


// ================================
// OPTIONAL: Projucer setup instead of CMake
// ================================
// 1) Open Projucer → New Project → Audio Plug-In.
// 2) In Project Settings:
//    - Plugin Formats: VST3 (and AU on macOS).
//    - Plugin is a MIDI effect: Enabled.
//    - Plugin wants MIDI input: Enabled.
//    - Plugin produces MIDI output: Enabled.
//    - Add modules: juce_audio_utils, juce_audio_processors, juce_audio_basics, juce_gui_basics, juce_gui_extra.
// 3) Replace the auto-generated Processor/Editor files with the four files above.
// 4) Enable C++17 or later in exporters.
// 5) Build. The resulting VST3/AU will appear in your build folder.

// ================================
// HOW IT WORKS
// ================================
// • UI: A single ToggleButton bound to an AudioParameterBool (blockNoteOn).
// • DSP: In processBlock(), when blockNoteOn is true, iterate the incoming MidiBuffer and copy all events except NoteOn into a new buffer, preserving sample-accurate timestamps via metadata.samplePosition, then swap buffers.
// • State: AudioProcessorValueTreeState stores the toggle so hosts can automate it and it persists with presets.

// ================================
// EXTENSION: 16個のチャンネル別チェックボックスに拡張する場合の要点
// ================================
// 1) パラメータを動的生成
//    for (int ch = 1; ch <= 16; ++ch)
//        params.push_back (std::make_unique<juce::AudioParameterBool>(
//            juce::String("blockCh") + juce::String(ch),
//            juce::String("Block Ch ") + juce::String(ch), false));
//
// 2) processBlock でフィルタ
//    const bool block[16] = { ... apvts.getRawParameterValue("blockCh1")->load() > 0.5f, ... };
//    for (const auto md : midi) {
//        const auto& m = md.getMessage();
//        if (m.isNoteOn()) {
//            const int ch = juce::jlimit(1, 16, m.getChannel());
//            if (block[ch-1]) continue; // 該当チャンネルのNoteOnのみドロップ
//        }
//        filtered.addEvent(m, md.samplePosition);
//    }
//
// 3) UI は Grid で16個の ToggleButton を並べ、ButtonAttachment を配列で保持
//    std::array<juce::ToggleButton, 16> toggles;
//    std::array<std::unique_ptr<ButtonAttachment>, 16> atts;
//    for (int i=0;i<16;++i){
//        addAndMakeVisible(toggles[i]);
//        toggles[i].setButtonText ("Ch " + juce::String(i+1));
//        atts[i] = std::make_unique<ButtonAttachment>(apvts, "blockCh" + juce::String(i+1), toggles[i]);
//    }
//    // resized() で 4x4 Grid に配置
