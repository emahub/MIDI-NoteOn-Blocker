// ================================
// Source/PluginProcessor.cpp
// ================================
#include "PluginProcessor.h"
#include "PluginEditor.h"

MidiNoteOnBlockerAudioProcessor::MidiNoteOnBlockerAudioProcessor()
#if ! JucePlugin_IsMidiEffect
     : AudioProcessor (BusesProperties().withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
#else
     : AudioProcessor (BusesProperties())
#endif
{
}

void MidiNoteOnBlockerAudioProcessor::prepareToPlay (double, int) {}
void MidiNoteOnBlockerAudioProcessor::releaseResources() {}

bool MidiNoteOnBlockerAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    // As a MIDI effect we don't care about audio layout, but hosts may still query.
    // Allow any symmetrical layout.
    if (layouts.getMainInputChannelSet() == layouts.getMainOutputChannelSet())
        return true;
    return false;
}

void MidiNoteOnBlockerAudioProcessor::processBlock (juce::AudioBuffer<float>& audio, juce::MidiBuffer& midi)
{
    juce::ignoreUnused (audio);

    const bool blockNoteOn = apvts.getRawParameterValue ("blockNoteOn")->load() > 0.5f;

    if (! blockNoteOn)
        return; // pass MIDI through unchanged

    juce::MidiBuffer filtered;
    filtered.ensureSize (midi.getNumEvents());

    for (const auto metadata : midi)
    {
        const auto& msg = metadata.getMessage();
        if (msg.isNoteOn())
            continue; // drop NoteOn

        filtered.addEvent (msg, metadata.samplePosition);
    }

    midi.swapWith (filtered);
}

juce::AudioProcessorEditor* MidiNoteOnBlockerAudioProcessor::createEditor()
{
    return new juce::GenericAudioProcessorEditor (*this); // or custom editor below
}

void MidiNoteOnBlockerAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    if (auto xml = state.createXml())
        copyXmlToBinary (*xml, destData);
}


void MidiNoteOnBlockerAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessorValueTreeState::ParameterLayout MidiNoteOnBlockerAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back (std::make_unique<juce::AudioParameterBool>(
        "blockNoteOn", "Block NoteOn", false));

    return { params.begin(), params.end() };
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MidiNoteOnBlockerAudioProcessor();
}