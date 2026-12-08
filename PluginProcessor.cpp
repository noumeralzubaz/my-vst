#include "PluginProcessor.h"
#include "PluginEditor.h"

AudioToMidiTriggerProcessor::AudioToMidiTriggerProcessor()
     : AudioProcessor (BusesProperties()
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
       forwardFFT(fftOrder),
       window(fftSize, juce::dsp::WindowingFunction<float>::hann)
{
    fifo.resize(fftSize, 0.0f);
    fftData.resize(fftSize * 2, 0.0f);
}

AudioToMidiTriggerProcessor::~AudioToMidiTriggerProcessor() {}

void AudioToMidiTriggerProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    fifoIndex = 0;
    activeNotes.clear();
}

void AudioToMidiTriggerProcessor::releaseResources() {}

bool AudioToMidiTriggerProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::mono()
        || layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

int AudioToMidiTriggerProcessor::frequencyToMidiNote(float frequency)
{
    if (frequency < 40.0f || frequency > 4000.0f) return -1;
    int note = static_cast<int>(std::round(69.0 + 12.0 * std::log2(frequency / 440.0)));
    return juce::jlimit(24, 108, note);
}

std::set<int> AudioToMidiTriggerProcessor::detectPolyphonicNotes()
{
    std::set<int> detectedNotes;
    std::copy(fifo.begin(), fifo.end(), fftData.begin());
    std::fill(fftData.begin() + fftSize, fftData.end(), 0.0f);

    window.multiplyWithWindowingTable(fftData.data(), fftSize);
    forwardFFT.performFrequencyOnlyForwardTransform(fftData.data());

    float maxMag = 0.0f;
    for (int i = 1; i < fftSize / 2; ++i)
        if (fftData[i] > maxMag) maxMag = fftData[i];

    if (maxMag < 1.0f) return detectedNotes;

    float peakCutoff = maxMag * 0.35f;
    int maxNotes = polyphonicMode.load() ? 4 : 1;

    for (int i = 2; i < (fftSize / 2) - 2; ++i)
    {
        if (fftData[i] > peakCutoff &&
            fftData[i] > fftData[i - 1] &&
            fftData[i] > fftData[i + 1])
        {
            float freq = (i * static_cast<float>(currentSampleRate)) / fftSize;
            int note = frequencyToMidiNote(freq);
            if (note != -1)
            {
                detectedNotes.insert(note);
                if (static_cast<int>(detectedNotes.size()) >= maxNotes)
                    break;
            }
        }
    }
    return detectedNotes;
}

void AudioToMidiTriggerProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    midiMessages.clear();

    const int numSamples = buffer.getNumSamples();
    const float* channelData = buffer.getReadPointer(0);

    float rms = buffer.getRMSLevel(0, 0, numSamples);
    float db = juce::Decibels::gainToDecibels(rms);

    for (int i = 0; i < numSamples; ++i)
    {
        fifo[fifoIndex++] = channelData[i];

        if (fifoIndex >= fftSize)
        {
            fifoIndex = 0;

            if (db > thresholdDb.load())
            {
                auto newNotes = detectPolyphonicNotes();

                for (int oldNote : activeNotes)
                {
                    if (newNotes.find(oldNote) == newNotes.end())
                        midiMessages.addEvent(juce::MidiMessage::noteOff(1, oldNote), i);
                }

                float normVel = juce::jmap(db, thresholdDb.load(), 0.0f, 0.35f, 1.0f);
                juce::uint8 vel = static_cast<juce::uint8>(juce::jlimit(25, 127, static_cast<int>(normVel * 127)));

                juce::String notesDisplay;
                for (int n : newNotes)
                {
                    if (activeNotes.find(n) == activeNotes.end())
                        midiMessages.addEvent(juce::MidiMessage::noteOn(1, n, vel), i);

                    notesDisplay += juce::MidiMessage::getMidiNoteName(n, true, true, 3) + " ";
                }

                activeNotes = newNotes;
                currentDetectedNotesText = notesDisplay.isEmpty() ? "..." : notesDisplay;
            }
            else
            {
                for (int oldNote : activeNotes)
                    midiMessages.addEvent(juce::MidiMessage::noteOff(1, oldNote), i);

                activeNotes.clear();
                currentDetectedNotesText = "Silent";
            }
        }
    }

    if (muteOriginalAudio.load())
        buffer.clear();
}

juce::AudioProcessorEditor* AudioToMidiTriggerProcessor::createEditor()
{
    return new AudioToMidiTriggerEditor (*this);
}

void AudioToMidiTriggerProcessor::getStateInformation (juce::MemoryBlock& destData) {}
void AudioToMidiTriggerProcessor::setStateInformation (const void* data, int sizeInBytes) {}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new AudioToMidiTriggerProcessor();
}
