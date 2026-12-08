#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class AudioToMidiTriggerEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    AudioToMidiTriggerEditor (AudioToMidiTriggerProcessor&);
    ~AudioToMidiTriggerEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    AudioToMidiTriggerProcessor& audioProcessor;

    juce::Slider thresholdSlider;
    juce::Label thresholdLabel;
    juce::ToggleButton muteButton { "Mute Original Audio" };
    juce::ToggleButton polyButton { "Polyphonic (Chords)" };
    juce::Label notesLabel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioToMidiTriggerEditor)
};
