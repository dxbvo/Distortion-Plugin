#pragma once

#include <JuceHeader.h>

class DistortionPluginAudioProcessor : public juce::AudioProcessor
{
public:
    DistortionPluginAudioProcessor();
    ~DistortionPluginAudioProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    float getDrive() const noexcept;
    void setDrive(float newDrive) noexcept;

    float getOutputGainDb() const noexcept;
    void setOutputGainDb(float newGainDb) noexcept;

    float getMix() const noexcept;
    void setMix(float newMix) noexcept;

    float getToneCutoffFreq() const noexcept;
    void setToneCutoffFreq(float newFreq) noexcept;

    float getClipAmount() const noexcept;

private:
    void updateToneFilter();

    float drive = 1.0f;
    float outputGainDb = 0.0f;
    float mix = 1.0f;
    float toneCutoffFreq = 20000.0f;
    float clipAmount = 0.0f;

    juce::dsp::ProcessorDuplicator<
        juce::dsp::IIR::Filter<float>,
        juce::dsp::IIR::Coefficients<float>
    > toneFilter;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DistortionPluginAudioProcessor)
};