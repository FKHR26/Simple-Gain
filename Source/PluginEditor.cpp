#include "PluginEditor.h"
#include <cmath>

//==============================================================
// Modern Gain LookAndFeel
//==============================================================

void ModernGainLookAndFeel::drawRotarySlider(
    juce::Graphics& g,
    int x,
    int y,
    int width,
    int height,
    float sliderPos,
    float rotaryStartAngle,
    float rotaryEndAngle,
    juce::Slider& slider
)
{
    using namespace juce;

    const auto bounds = Rectangle<float>(
        (float)x,
        (float)y,
        (float)width,
        (float)height
    );

    const auto centre = bounds.getCentre();

    const float radius =
        jmin(bounds.getWidth(), bounds.getHeight()) * 0.5f - 5.0f;

    const float arcRadius = radius - 4.0f;
    const float knobRadius = radius - 19.0f;

    // Clamp slider position.
    const float normalizedPosition = jlimit(
        0.0f,
        1.0f,
        sliderPos
    );

    // Shared angle for arc and needle.
    const float angle =
        rotaryStartAngle
        + normalizedPosition * (rotaryEndAngle - rotaryStartAngle);

    // Neon accent colour.
    const Colour accentColour(0xff42E6D0);

    const bool isHovered = slider.isMouseOverOrDragging();

    //==========================================================
    // Background track
    //==========================================================

    Path backgroundArc;

    backgroundArc.addCentredArc(
        centre.x,
        centre.y,
        arcRadius,
        arcRadius,
        0.0f,
        rotaryStartAngle,
        rotaryEndAngle,
        true
    );

    g.setColour(Colour(0xff344151));

    g.strokePath(
        backgroundArc,
        PathStrokeType(
            5.5f,
            PathStrokeType::curved,
            PathStrokeType::rounded
        )
    );

    //==========================================================
    // Active progress arc
    //==========================================================

    if (normalizedPosition > 0.0001f)
    {
        Path activeArc;

        activeArc.addCentredArc(
            centre.x,
            centre.y,
            arcRadius,
            arcRadius,
            0.0f,
            rotaryStartAngle,
            angle,
            true
        );

        const float glowStrength = isHovered ? 1.0f : 0.65f;

        // Outer glow.
        g.setColour(
            accentColour.withAlpha(0.07f * glowStrength)
        );

        g.strokePath(
            activeArc,
            PathStrokeType(18.0f)
        );

        // Middle glow.
        g.setColour(
            accentColour.withAlpha(0.13f * glowStrength)
        );

        g.strokePath(
            activeArc,
            PathStrokeType(11.0f)
        );

        // Inner glow.
        g.setColour(
            accentColour.withAlpha(0.25f * glowStrength)
        );

        g.strokePath(
            activeArc,
            PathStrokeType(7.0f)
        );

        // Main illuminated arc.
        g.setColour(accentColour);

        g.strokePath(
            activeArc,
            PathStrokeType(
                5.0f,
                PathStrokeType::curved,
                PathStrokeType::rounded
            )
        );
    }

    //==========================================================
    // Dark metallic knob
    //==========================================================

    Rectangle<float> knobBounds(
        centre.x - knobRadius,
        centre.y - knobRadius,
        knobRadius * 2.0f,
        knobRadius * 2.0f
    );

    // Subtle shadow.
    g.setColour(Colours::black.withAlpha(0.4f));

    g.fillEllipse(
        knobBounds.translated(0.0f, 3.0f)
    );

    // Metallic gradient.
    ColourGradient knobGradient(
        Colour(0xff39495D),
        centre.x,
        centre.y - knobRadius,
        Colour(0xff171F2B),
        centre.x,
        centre.y + knobRadius,
        false
    );

    g.setGradientFill(knobGradient);
    g.fillEllipse(knobBounds);

    // Outer border.
    g.setColour(Colour(0xff536276).withAlpha(0.65f));

    g.drawEllipse(
        knobBounds,
        1.5f
    );

    //==========================================================
    // Short illuminated needle
    //==========================================================

    // Keep needle inside the knob.
    const float pointerStart = knobRadius * 0.16f;
    const float pointerEnd = knobRadius * 0.54f;

    // IMPORTANT:
    // JUCE arc convention:
    // 0 radians = top
    // Angles increase clockwise.

    const float x1 =
        centre.x + std::sin(angle) * pointerStart;

    const float y1 =
        centre.y - std::cos(angle) * pointerStart;

    const float x2 =
        centre.x + std::sin(angle) * pointerEnd;

    const float y2 =
        centre.y - std::cos(angle) * pointerEnd;

    // Pointer glow.
    g.setColour(
        accentColour.withAlpha(0.25f)
    );

    g.drawLine(
        x1, y1,
        x2, y2,
        8.0f
    );

    // Main needle.
    g.setColour(
        Colour(0xffB4FFF5)
    );

    g.drawLine(
        x1, y1,
        x2, y2,
        3.0f
    );

    // Center point.
    g.setColour(accentColour);

    g.fillEllipse(
        Rectangle<float>(
            centre.x - 4.0f,
            centre.y - 4.0f,
            8.0f,
            8.0f
        )
    );
}

//==============================================================
// Constructor
//==============================================================

SimpleGainAudioProcessorEditor::SimpleGainAudioProcessorEditor(
    SimpleGainAudioProcessor& processor
)
    : juce::AudioProcessorEditor(&processor)
{
    // Apply modern slider appearance.
    gainSlider.setLookAndFeel(&lookAndFeel);

    // Slider text colours.
    gainSlider.setColour(
        juce::Slider::textBoxTextColourId,
        juce::Colour(0xffE8F0F8)
    );

    gainSlider.setColour(
        juce::Slider::textBoxBackgroundColourId,
        juce::Colour(0xff202A38)
    );

    gainSlider.setColour(
        juce::Slider::textBoxOutlineColourId,
        juce::Colour(0xff344151)
    );

    // Gain slider configuration.
    gainSlider.setSliderStyle(
        juce::Slider::RotaryHorizontalVerticalDrag
    );

    gainSlider.setTextBoxStyle(
        juce::Slider::TextBoxBelow,
        false,
        90,
        24
    );

    gainSlider.setTextValueSuffix("x");
    gainSlider.setNumDecimalPlacesToDisplay(2);

    addAndMakeVisible(gainSlider);

    // Connect slider to the plugin parameter.
    gainAttachment = std::make_unique<
        juce::AudioProcessorValueTreeState::SliderAttachment
    >(
        processor.parameters,
        "gain",
        gainSlider
    );

    setSize(360, 300);
}

//==============================================================
// Destructor
//==============================================================

SimpleGainAudioProcessorEditor::~SimpleGainAudioProcessorEditor()
{
    gainSlider.setLookAndFeel(nullptr);
}

//==============================================================
// Draw interface
//==============================================================

void SimpleGainAudioProcessorEditor::paint(
    juce::Graphics& graphics
)
{
    // Dark background.
    graphics.fillAll(
        juce::Colour(0xff171A22)
    );

    // Title.
    graphics.setColour(
        juce::Colours::white
    );

    graphics.setFont(
        juce::FontOptions(24.0f)
            .withName("Inter")
            .withStyle("Bold")
    );

    graphics.drawFittedText(
        "SIMPLE GAIN",
        0,
        18,
        getWidth(),
        40,
        juce::Justification::centred,
        1
    );

    // Subtitle.
    graphics.setColour(
        juce::Colour(0xffAAB3C2)
    );

    graphics.setFont(
        juce::FontOptions(12.0f)
    );

    graphics.drawFittedText(
        "FKHR26", // Don't change this, it's my signature.
        0,
        getHeight() - 28,
        getWidth(),
        18,
        juce::Justification::centred,
        1
    );
}

//==============================================================
// Component layout
//==============================================================

void SimpleGainAudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds().reduced(20);

    bounds.removeFromTop(55);
    bounds.removeFromBottom(28);

    gainSlider.setBounds(
        bounds.withSizeKeepingCentre(170, 170)
    );
}