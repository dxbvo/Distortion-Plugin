#include "PluginProcessor.h"
#include "PluginEditor.h"

DistortionPluginAudioProcessorEditor::DistortionPluginAudioProcessorEditor (DistortionPluginAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    // Drive
    driveSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    driveSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    driveSlider.setRange(1.0, 10.0, 0.01);
    driveSlider.setValue(audioProcessor.getDrive());
    driveSlider.setNumDecimalPlacesToDisplay(2);
    driveSlider.setTextValueSuffix(" x");
    driveSlider.addListener(this);
    addAndMakeVisible(driveSlider);

    driveLabel.setText("DRIVE", juce::dontSendNotification);
    driveLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(driveLabel);

    // Ceiling
    outputSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    outputSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    outputSlider.setRange(-10.0, 0.0, 0.1);
    outputSlider.setValue(audioProcessor.getOutputGainDb());
    outputSlider.setNumDecimalPlacesToDisplay(1);
    outputSlider.setTextValueSuffix(" dB");
    outputSlider.addListener(this);
    addAndMakeVisible(outputSlider);

    outputLabel.setText("CEILING", juce::dontSendNotification);
    outputLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(outputLabel);

    // Mix
    mixSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    mixSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    mixSlider.setRange(0.0, 1.0, 0.01);
    mixSlider.setValue(audioProcessor.getMix());
    mixSlider.setNumDecimalPlacesToDisplay(2);
    mixSlider.addListener(this);
    addAndMakeVisible(mixSlider);

    mixLabel.setText("MIX", juce::dontSendNotification);
    mixLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(mixLabel);

    // Tone
    toneSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    toneSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 70, 20);
    toneSlider.setRange(20.0, 20000.0, 1.0);
    toneSlider.setSkewFactorFromMidPoint(1000.0);
    toneSlider.setValue(audioProcessor.getToneCutoffFreq());
    toneSlider.setNumDecimalPlacesToDisplay(0);
    toneSlider.setTextValueSuffix(" Hz");
    toneSlider.addListener(this);
    addAndMakeVisible(toneSlider);

    toneLabel.setText("TONE", juce::dontSendNotification);
    toneLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(toneLabel);

    setSize(460, 380);

    startTimerHz(60);
}

DistortionPluginAudioProcessorEditor::~DistortionPluginAudioProcessorEditor()
{
    driveSlider.removeListener(this);
    outputSlider.removeListener(this);
    mixSlider.removeListener(this);
    toneSlider.removeListener(this);
    stopTimer();
}

void DistortionPluginAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff1e1e1e));

    auto area = getLocalBounds().toFloat();

    g.setColour(juce::Colour(0xff2a2a2a));
    g.fillRoundedRectangle(area.reduced(10.0f), 15.0f);

    g.setColour(juce::Colours::white);
    g.setFont(24.0f);
    g.drawText("Distortion", 20, 15, 200, 30, juce::Justification::left);

    g.setColour(juce::Colour(0x30ffffff));
    g.drawRoundedRectangle(area.reduced(10.0f), 15.0f, 1.5f);

    // Clip meter
    const float raw = juce::jlimit(0.0f, 1.0f, meterValue);
    const float clipValue = std::pow(raw, 0.5f);

    juce::Rectangle<float> meterBounds(getWidth() - 70.0f, 70.0f, 18.0f, 220.0f);

    g.setColour(juce::Colour(0xff1a1a1a));
    g.fillRoundedRectangle(meterBounds, 6.0f);

    g.setColour(juce::Colour(0x40ffffff));
    g.drawRoundedRectangle(meterBounds, 6.0f, 1.0f);

    const auto fillHeight = meterBounds.getHeight() * clipValue;
    juce::Rectangle<float> fill(
        meterBounds.getX(),
        meterBounds.getBottom() - fillHeight,
        meterBounds.getWidth(),
        fillHeight
    );

    auto meterColour = juce::Colours::orange;
    if (clipValue > 0.85f)
        meterColour = juce::Colours::red;
    else if (clipValue > 0.55f)
        meterColour = juce::Colours::yellow;

    g.setColour(meterColour);
    g.fillRoundedRectangle(fill, 6.0f);

    g.setColour(juce::Colours::white);
    g.setFont(12.0f);
    g.drawText("CLIP", static_cast<int>(meterBounds.getX()) - 10, 295, 40, 16, juce::Justification::centred);
}

void DistortionPluginAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(20);
    area.removeFromRight(50); 

    area.removeFromTop(55);
    area = area.reduced(10, 5);

    auto topRow = area.removeFromTop((area.getHeight() - 20) / 2);
    area.removeFromTop(20);
    auto bottomRow = area;

    auto topLeft = topRow.removeFromLeft((topRow.getWidth() - 20) / 2);
    topRow.removeFromLeft(20);
    auto topRight = topRow;

    auto bottomLeft = bottomRow.removeFromLeft((bottomRow.getWidth() - 20) / 2);
    bottomRow.removeFromLeft(20);
    auto bottomRight = bottomRow;

    const int knobSize = 100;
    const int labelHeight = 20;
    const int knobLabelGap = 6;

    auto placeKnobWithLabel = [=](juce::Rectangle<int> cell,
                                  juce::Slider& slider,
                                  juce::Label& label)
    {
        cell = cell.reduced(5);

        const int blockHeight = knobSize + knobLabelGap + labelHeight;
        auto block = cell.withSizeKeepingCentre(knobSize, blockHeight);

        auto knobBounds = block.removeFromTop(knobSize);
        auto labelBounds = block.removeFromTop(knobLabelGap + labelHeight)
                                .withTrimmedTop(knobLabelGap);

        slider.setBounds(knobBounds);
        label.setBounds(labelBounds);
    };

    placeKnobWithLabel(topLeft, driveSlider, driveLabel);
    placeKnobWithLabel(topRight, outputSlider, outputLabel);
    placeKnobWithLabel(bottomLeft, mixSlider, mixLabel);
    placeKnobWithLabel(bottomRight, toneSlider, toneLabel);
}

void DistortionPluginAudioProcessorEditor::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &driveSlider)
    {
        audioProcessor.setDrive(static_cast<float>(driveSlider.getValue()));
    }
    else if (slider == &outputSlider)
    {
        audioProcessor.setOutputGainDb(static_cast<float>(outputSlider.getValue()));
    }
    else if (slider == &mixSlider)
    {
        audioProcessor.setMix(static_cast<float>(mixSlider.getValue()));
    }
    else if (slider == &toneSlider)
    {
        audioProcessor.setToneCutoffFreq(static_cast<float>(toneSlider.getValue()));
    }
}

void DistortionPluginAudioProcessorEditor::timerCallback()
{
    const float target = juce::jlimit(0.0f, 1.0f, audioProcessor.getClipAmount());

    // Fast rise, slower fall
    constexpr float attack = 0.55f;
    constexpr float release = 0.08f;

    if (target > meterValue)
        meterValue += (target - meterValue) * attack;
    else
        meterValue += (target - meterValue) * release;

    // Snap tiny values to zero
    if (meterValue < 0.001f)
        meterValue = 0.0f;

    repaint();
}

