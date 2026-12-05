#pragma once

#include <juce_audio_utils/juce_audio_utils.h>

class SimpleGainAudioProcessor final : public juce::AudioProcessor
{
public:
    SimpleGainAudioProcessor();
    ~SimpleGainAudioProcessor() override = default;

    // Audio processing
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;

    void processBlock(
        juce::AudioBuffer<float>& buffer,
        juce::MidiBuffer& midiMessages
    ) override;

    // Plugin information
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;

    double getTailLengthSeconds() const override;

    // Programs
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;

    const juce::String getProgramName(int index) override;
    void changeProgramName(
        int index,
        const juce::String& newName
    ) override;

    // Editor
    bool hasEditor() const override;
    juce::AudioProcessorEditor* createEditor() override;

    // Save and restore plugin state
    void getStateInformation(
        juce::MemoryBlock& destinationData
    ) override;

    void setStateInformation(
        const void* data,
        int sizeInBytes
    ) override;

    // Parameters
    static juce::AudioProcessorValueTreeState::ParameterLayout
        createParameterLayout();

    juce::AudioProcessorValueTreeState parameters;

private:
    juce::SmoothedValue<
        float,
        juce::ValueSmoothingTypes::Linear
    > gainSmoother;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(
        SimpleGainAudioProcessor
    )
};