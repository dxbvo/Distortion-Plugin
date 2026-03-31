#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class DistortionPluginAudioProcessorEditor  : public juce::AudioProcessorEditor,
                                              private juce::Slider::Listener,
                                              private juce::Timer
{
public:
    explicit DistortionPluginAudioProcessorEditor (DistortionPluginAudioProcessor&);
    ~DistortionPluginAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void sliderValueChanged(juce::Slider* slider) override;
    void timerCallback() override;

    DistortionPluginAudioProcessor& audioProcessor;

    juce::Slider driveSlider;
    juce::Label driveLabel;

    juce::Slider outputSlider;
    juce::Label outputLabel;

    juce::Slider mixSlider;
    juce::Label mixLabel;

    juce::Slider toneSlider;
    juce::Label toneLabel;

    float meterValue = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DistortionPluginAudioProcessorEditor)
};