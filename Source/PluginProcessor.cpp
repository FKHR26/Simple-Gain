#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================
// Constructor
//==============================================================

SimpleGainAudioProcessor::SimpleGainAudioProcessor()
    : juce::AudioProcessor(
        BusesProperties()
            .withInput(
                "Input",
                juce::AudioChannelSet::stereo(),
                true
            )
            .withOutput(
                "Output",
                juce::AudioChannelSet::stereo(),
                true
            )
    ),
    parameters(
        *this,
        nullptr,
        "PARAMETERS",
        createParameterLayout()
    )
{
}

//==============================================================
// Parameters
//==============================================================

juce::AudioProcessorValueTreeState::ParameterLayout
SimpleGainAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add(
        std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID { "gain", 1 },
            "Gain",
            juce::NormalisableRange<float> {
                0.0f,
                10.0f,
                0.01f
            },
            1.0f
        )
    );

    return layout;
}

//==============================================================
// Audio preparation
//==============================================================

void SimpleGainAudioProcessor::prepareToPlay(
    double sampleRate,
    int samplesPerBlock
)
{
    juce::ignoreUnused(samplesPerBlock);

    gainSmoother.reset(sampleRate, 0.02);

    if (auto* gain = parameters.getRawParameterValue("gain"))
    {
        gainSmoother.setCurrentAndTargetValue(gain->load());
    }
}

void SimpleGainAudioProcessor::releaseResources()
{
}

//==============================================================
// Channel configuration
//==============================================================

bool SimpleGainAudioProcessor::isBusesLayoutSupported(
    const BusesLayout& layouts
) const
{
    const auto output = layouts.getMainOutputChannelSet();

    if (output != juce::AudioChannelSet::mono()
        && output != juce::AudioChannelSet::stereo())
    {
        return false;
    }

    return layouts.getMainInputChannelSet() == output;
}

//==============================================================
// Main audio processing
//==============================================================

void SimpleGainAudioProcessor::processBlock(
    juce::AudioBuffer<float>& buffer,
    juce::MidiBuffer& midiMessages
)
{
    juce::ScopedNoDenormals noDenormals;

    juce::ignoreUnused(midiMessages);

    // Clear unused output channels.
    for (int channel = getTotalNumInputChannels();
         channel < getTotalNumOutputChannels();
         ++channel)
    {
        buffer.clear(channel, 0, buffer.getNumSamples());
    }

    // Read gain parameter.
    if (auto* gain = parameters.getRawParameterValue("gain"))
    {
        gainSmoother.setTargetValue(gain->load());
    }

    const int numSamples = buffer.getNumSamples();
    const int numChannels = getTotalNumOutputChannels();

    // Apply gain with smoothing.
    for (int sample = 0; sample < numSamples; ++sample)
    {
        const float currentGain = gainSmoother.getNextValue();

        for (int channel = 0; channel < numChannels; ++channel)
        {
            buffer.getWritePointer(channel)[sample] *= currentGain;
        }
    }
}

//==============================================================
// Plugin information
//==============================================================

const juce::String SimpleGainAudioProcessor::getName() const
{
    return "Simple Gain";
}

bool SimpleGainAudioProcessor::acceptsMidi() const
{
    return false;
}

bool SimpleGainAudioProcessor::producesMidi() const
{
    return false;
}

bool SimpleGainAudioProcessor::isMidiEffect() const
{
    return false;
}

double SimpleGainAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

//==============================================================
// Programs
//==============================================================

int SimpleGainAudioProcessor::getNumPrograms()
{
    return 1;
}

int SimpleGainAudioProcessor::getCurrentProgram()
{
    return 0;
}

void SimpleGainAudioProcessor::setCurrentProgram(int index)
{
    juce::ignoreUnused(index);
}

const juce::String SimpleGainAudioProcessor::getProgramName(int index)
{
    juce::ignoreUnused(index);
    return {};
}

void SimpleGainAudioProcessor::changeProgramName(
    int index,
    const juce::String& newName
)
{
    juce::ignoreUnused(index, newName);
}

//==============================================================
// Editor
//==============================================================

bool SimpleGainAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor*
SimpleGainAudioProcessor::createEditor()
{
    return new SimpleGainAudioProcessorEditor(*this);
}

//==============================================================
// Save plugin state
//==============================================================

void SimpleGainAudioProcessor::getStateInformation(
    juce::MemoryBlock& destinationData
)
{
    const auto state = parameters.copyState();

    std::unique_ptr<juce::XmlElement> xml(state.createXml());

    if (xml != nullptr)
    {
        copyXmlToBinary(*xml, destinationData);
    }
}

void SimpleGainAudioProcessor::setStateInformation(
    const void* data,
    int sizeInBytes
)
{
    std::unique_ptr<juce::XmlElement> xmlState(
        getXmlFromBinary(data, sizeInBytes)
    );

    if (xmlState != nullptr
        && xmlState->hasTagName(parameters.state.getType()))
    {
        parameters.replaceState(
            juce::ValueTree::fromXml(*xmlState)
        );
    }
}

//==============================================================
// Plugin factory
//==============================================================

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new SimpleGainAudioProcessor();
}