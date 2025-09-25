// ================================
// Source/PluginEditor.h (Custom UI with a ToggleButton)
// ================================
#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class MidiNoteOnBlockerAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit MidiNoteOnBlockerAudioProcessorEditor (MidiNoteOnBlockerAudioProcessor&);
    ~MidiNoteOnBlockerAudioProcessorEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    MidiNoteOnBlockerAudioProcessor& processor;

    juce::ToggleButton blockToggle { "Block NoteOn" };
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;
    std::unique_ptr<ButtonAttachment> blockToggleAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MidiNoteOnBlockerAudioProcessorEditor)
};