#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

class RecenterAudioProcessorEditor : public juce::AudioProcessorEditor,
                                      private juce::Timer
{
public:
    explicit RecenterAudioProcessorEditor (RecenterAudioProcessor&);
    ~RecenterAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;

    RecenterAudioProcessor& processor;

    juce::Slider strengthSlider, speedSlider;
    juce::Label  strengthLabel, speedLabel, titleLabel;
    juce::ToggleButton bypassButton { "Bypass" };

    juce::AudioProcessorValueTreeState::SliderAttachment strengthAttachment;
    juce::AudioProcessorValueTreeState::SliderAttachment speedAttachment;
    juce::AudioProcessorValueTreeState::ButtonAttachment bypassAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RecenterAudioProcessorEditor)
};
