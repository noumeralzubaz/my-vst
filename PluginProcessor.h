#pragma once
#include <JuceHeader.h>
#include <vector>
#include <set>
#include <cmath>

class AudioToMidiTriggerProcessor : public juce::AudioProcessor
{
public:
    AudioToMidiTriggerProcessor();
    ~AudioToMidiTriggerProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Audio2MidiPoly"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return true; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    std::atomic<float> thresholdDb { -35.0f };
    std::atomic<bool> muteOriginalAudio { true };
    std::atomic<bool> polyphonicMode { true };
    juce::String currentDetectedNotesText { "Waiting for audio..." };

private:
    static constexpr int fftOrder = 12;
    static constexpr int fftSize = 1 << fftOrder;

    juce::dsp::FFT forwardFFT;
    juce::dsp::WindowingFunction<float> window;

    std::vector<float> fifo;
    std::vector<float> fftData;
    int fifoIndex = 0;
    double currentSampleRate = 44100.0;

    std::set<int> activeNotes;

    int frequencyToMidiNote(float frequency);
    std::set<int> detectPolyphonicNotes();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioToMidiTriggerProcessor)
};
