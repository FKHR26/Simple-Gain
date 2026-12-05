#include <juce_gui_extra/juce_gui_extra.h>
#include <memory>

class MainComponent : public juce::Component
{
public:
    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(0xff20242b));

        g.setColour(juce::Colours::white);
        g.setFont(28.0f);

        g.drawFittedText(
            "JUCE + CMake works!",
            getLocalBounds(),
            juce::Justification::centred,
            1
        );
    }
};

class MainWindow : public juce::DocumentWindow
{
public:
    MainWindow()
        : juce::DocumentWindow(
            "JUCE CMake Test",
            juce::Colours::darkgrey,
            juce::DocumentWindow::allButtons
        )
    {
        setUsingNativeTitleBar(true);
        setContentOwned(new MainComponent(), true);
        centreWithSize(640, 400);
        setVisible(true);
    }

    void closeButtonPressed() override
    {
        juce::JUCEApplication::getInstance()
            ->systemRequestedQuit();
    }
};

class JuceCMakeTestApplication : public juce::JUCEApplication
{
public:
    const juce::String getApplicationName() override
    {
        return "JUCE CMake Test";
    }

    const juce::String getApplicationVersion() override
    {
        return "1.0";
    }

    void initialise(const juce::String&) override
    {
        mainWindow = std::make_unique<MainWindow>();
    }

    void shutdown() override
    {
        mainWindow.reset();
    }

private:
    std::unique_ptr<MainWindow> mainWindow;
};

START_JUCE_APPLICATION(JuceCMakeTestApplication)