#pragma once
#include <JuceHeader.h>

class VitalTuneAudioProcessor : public juce::AudioProcessor {
public:
    VitalTuneAudioProcessor();
    ~VitalTuneAudioProcessor() override = default;
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "VitalTune"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    juce::AudioProcessorValueTreeState parameters;
    std::atomic<float> detectedHz { 0.0f };
    std::atomic<int> detectedMidi { -1 };
    std::atomic<float> correctionRatio { 1.0f };
    std::array<std::atomic<bool>, 12> noteEnabled;
    void setNoteEnabled(int note, bool enabled) { if (note >= 0 && note < 12) noteEnabled[(size_t)note].store(enabled); }
    bool isNoteEnabled(int note) const { return note >= 0 && note < 12 && noteEnabled[(size_t)note].load(); }
private:
    float detectPitchHz(const float* data, int n) const;
    int nearestAllowedMidi(float hz, int keyRoot, int scaleIndex) const;
    juce::AudioBuffer<float> ringBuffer;
    int writeIndex = 0;
    double sr = 44100.0;
    float smoothedRatio = 1.0f;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(VitalTuneAudioProcessor)
};
