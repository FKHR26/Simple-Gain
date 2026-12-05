#pragma once

#include "PluginProcessor.h"
#include <memory>

class ModernGainLookAndFeel final : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider(
        juce::Graphics& g,
        int x,
        int y,
        int width,
        int height,
        float sliderPos,
        float rotaryStartAngle,
        float rotaryEndAngle,
        juce::Slider& slider
    ) override;
};

class SimpleGainAudioProcessorEditor final
    : public juce::AudioProcessorEditor
{
public:
    explicit SimpleGainAudioProcessorEditor(
        SimpleGainAudioProcessor& processor
    );

    ~SimpleGainAudioProcessorEditor() override;

    void paint(juce::Graphics& graphics) override;
    void resized() override;

private:
    ModernGainLookAndFeel lookAndFeel;
    juce::Slider gainSlider;

    std::unique_ptr<
        juce::AudioProcessorValueTreeState::SliderAttachment
    > gainAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(
        SimpleGainAudioProcessorEditor
    )
};