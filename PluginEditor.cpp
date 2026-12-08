#include "PluginProcessor.h"
#include "PluginEditor.h"

AudioToMidiTriggerEditor::AudioToMidiTriggerEditor (AudioToMidiTriggerProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setSize (380, 220);

    thresholdSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    thresholdSlider.setRange(-60.0, 0.0, 0.5);
    thresholdSlider.setValue(audioProcessor.thresholdDb.load());
    thresholdSlider.setTextValueSuffix(" dB");
    thresholdSlider.onValueChange = [this] {
        audioProcessor.thresholdDb.store(static_cast<float>(thresholdSlider.getValue()));
    };
    addAndMakeVisible(thresholdSlider);

    thresholdLabel.setText("Sensitivity Threshold", juce::dontSendNotification);
    addAndMakeVisible(thresholdLabel);

    muteButton.setToggleState(audioProcessor.muteOriginalAudio.load(), juce::dontSendNotification);
    muteButton.onClick = [this] {
        audioProcessor.muteOriginalAudio.store(muteButton.getToggleState());
    };
    addAndMakeVisible(muteButton);

    polyButton.setToggleState(audioProcessor.polyphonicMode.load(), juce::dontSendNotification);
    polyButton.onClick = [this] {
        audioProcessor.polyphonicMode.store(polyButton.getToggleState());
    };
    addAndMakeVisible(polyButton);

    notesLabel.setFont(juce::Font(24.0f, juce::Font::bold));
    notesLabel.setJustificationType(juce::Justification::centred);
    notesLabel.setColour(juce::Label::textColourId, juce::Colours::cyan);
    addAndMakeVisible(notesLabel);

    startTimerHz(30);
}

AudioToMidiTriggerEditor::~AudioToMidiTriggerEditor() {}

void AudioToMidiTriggerEditor::timerCallback()
{
    notesLabel.setText(audioProcessor.currentDetectedNotesText, juce::dontSendNotification);
}

void AudioToMidiTriggerEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour(0xff1e1e24));
    g.setColour (juce::Colours::white);
    g.setFont (16.0f);
    g.drawFittedText ("Audio2Midi Poly Trigger", 10, 10, getWidth() - 20, 25, juce::Justification::centred, 1);
}

void AudioToMidiTriggerEditor::resized()
{
    notesLabel.setBounds(20, 45, getWidth() - 40, 45);
    thresholdLabel.setBounds(20, 100, 150, 25);
    thresholdSlider.setBounds(20, 125, getWidth() - 40, 30);
    muteButton.setBounds(20, 170, 170, 30);
    polyButton.setBounds(200, 170, 170, 30);
}
