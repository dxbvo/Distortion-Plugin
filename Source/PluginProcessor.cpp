#include "PluginProcessor.h"
#include "PluginEditor.h"

DistortionPluginAudioProcessor::DistortionPluginAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       )
#endif
{
}

DistortionPluginAudioProcessor::~DistortionPluginAudioProcessor()
{
}

const juce::String DistortionPluginAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool DistortionPluginAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool DistortionPluginAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool DistortionPluginAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double DistortionPluginAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int DistortionPluginAudioProcessor::getNumPrograms()
{
    return 1;
}

int DistortionPluginAudioProcessor::getCurrentProgram()
{
    return 0;
}

void DistortionPluginAudioProcessor::setCurrentProgram (int)
{
}

const juce::String DistortionPluginAudioProcessor::getProgramName (int)
{
    return {};
}

void DistortionPluginAudioProcessor::changeProgramName (int, const juce::String&)
{
}

void DistortionPluginAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32>(samplesPerBlock);
    spec.numChannels = static_cast<juce::uint32>(getTotalNumOutputChannels());

    toneFilter.prepare(spec);
    updateToneFilter();
}

void DistortionPluginAudioProcessor::releaseResources()
{
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool DistortionPluginAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
}
#endif

void DistortionPluginAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                                   juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    const int numChannels = buffer.getNumChannels();
    const int numSamples = buffer.getNumSamples();

    const float ceilingLinear = juce::Decibels::decibelsToGain(outputGainDb);

    float maxClip = 0.0f;

    for (int channel = 0; channel < numChannels; ++channel)
    {
        float* channelData = buffer.getWritePointer(channel);

        for (int sample = 0; sample < numSamples; ++sample)
        {
            const float dry = channelData[sample];

            // Distortion
            float wet = std::tanh(drive * dry);

            // Mix
            const float blended = (1.0f - mix) * dry + mix * wet;

            // Ceiling
            channelData[sample] = juce::jlimit(-ceilingLinear, ceilingLinear, blended);

            const float excess = std::max(0.0f, std::abs(blended) - ceilingLinear);
            const float normalizedExcess = ceilingLinear > 0.0f ? excess / ceilingLinear : 0.0f;
            maxClip = juce::jmax(maxClip, normalizedExcess);
        }
    }

    clipAmount = maxClip;
    if (clipAmount < 0.001f)
        clipAmount = 0.0f;
        // Tone filter (low-pass)
        juce::dsp::AudioBlock<float> block(buffer);
        toneFilter.process(juce::dsp::ProcessContextReplacing<float>(block));


    
}

bool DistortionPluginAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* DistortionPluginAudioProcessor::createEditor()
{
    return new DistortionPluginAudioProcessorEditor (*this);
}

void DistortionPluginAudioProcessor::getStateInformation (juce::MemoryBlock&)
{
}

void DistortionPluginAudioProcessor::setStateInformation (const void*, int)
{
}

float DistortionPluginAudioProcessor::getDrive() const noexcept
{
    return drive;
}

void DistortionPluginAudioProcessor::setDrive(float newDrive) noexcept
{
    drive = newDrive;
}

float DistortionPluginAudioProcessor::getOutputGainDb() const noexcept
{
    return outputGainDb;
}

void DistortionPluginAudioProcessor::setOutputGainDb(float newGainDb) noexcept
{
    outputGainDb = newGainDb;
}

float DistortionPluginAudioProcessor::getMix() const noexcept
{
    return mix;
}

void DistortionPluginAudioProcessor::setMix(float newMix) noexcept
{
    mix = juce::jlimit(0.0f, 1.0f, newMix);
}

float DistortionPluginAudioProcessor::getToneCutoffFreq() const noexcept
{
    return toneCutoffFreq;
}

void DistortionPluginAudioProcessor::setToneCutoffFreq(float newFreq) noexcept
{
    toneCutoffFreq = juce::jlimit(20.0f, 20000.0f, newFreq);
    updateToneFilter();
}

void DistortionPluginAudioProcessor::updateToneFilter()
{
    const auto sampleRate = getSampleRate();

    if (sampleRate <= 0.0)
        return;

    *toneFilter.state = *juce::dsp::IIR::Coefficients<float>::makeLowPass(
        sampleRate,
        toneCutoffFreq
    );
}

float DistortionPluginAudioProcessor::getClipAmount() const noexcept
{
    return clipAmount;
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new DistortionPluginAudioProcessor();
}