#pragma once
#include "PluginProcessor.h"
class VitalTuneAudioProcessorEditor : public juce::AudioProcessorEditor, private juce::Timer {
public:
    explicit VitalTuneAudioProcessorEditor(VitalTuneAudioProcessor&);~VitalTuneAudioProcessorEditor()override;
    void paint(juce::Graphics&)override;void resized()override;
private:
    VitalTuneAudioProcessor& proc;juce::Image emblem;
    juce::Slider retune,human,mix,formant;juce::ComboBox key,scale,preset;juce::ToggleButton correction;
    juce::Label retuneLabel,humanLabel,mixLabel,formantLabel,keyLabel,scaleLabel,presetLabel;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>retuneAttach,humanAttach,mixAttach,formantAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>keyAttach,scaleAttach;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>correctionAttach;
    void styleSlider(juce::Slider&,juce::Label&,const juce::String&);void timerCallback()override;void applyPreset(int);void drawKeyboard(juce::Graphics&,juce::Rectangle<int>);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(VitalTuneAudioProcessorEditor)
};
