#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
LoaderAudioProcessorEditor::LoaderAudioProcessorEditor (LoaderAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    // Input Gain
    inputGainSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    inputGainSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 20);
    addAndMakeVisible(inputGainSlider);
    inputGainLabel.setText("Input Gain", juce::dontSendNotification);
    inputGainLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(inputGainLabel);
    inputGainAttachment = std::make_unique<SliderAttachment>(audioProcessor.apvts, "Input", inputGainSlider);

    // Output Gain
    outputGainSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    outputGainSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 20);
    addAndMakeVisible(outputGainSlider);
    outputGainLabel.setText("Output Gain", juce::dontSendNotification);
    outputGainLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(outputGainLabel);
    outputGainAttachment = std::make_unique<SliderAttachment>(audioProcessor.apvts, "Output", outputGainSlider);

    // Mix
    mixSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    mixSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 20);
    addAndMakeVisible(mixSlider);
    mixLabel.setText("Dry/Wet", juce::dontSendNotification);
    mixLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(mixLabel);
    mixAttachment = std::make_unique<SliderAttachment>(audioProcessor.apvts, "Mix", mixSlider);

    // Load Button
    addAndMakeVisible(loadButton);
    loadButton.onClick = [this]
    {
        fileChooser = std::make_unique<juce::FileChooser> ("Select Impulse Response", juce::File(), "*.wav;*.ir");
        auto folderChooserFlags = juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;

        fileChooser->launchAsync (folderChooserFlags, [this] (const juce::FileChooser& chooser)
        {
            auto file = chooser.getResult();
            if (file.existsAsFile())
            {
                audioProcessor.loadImpulseResponse(file);
                irNameLabel.setText(file.getFileName(), juce::dontSendNotification);
            }
        });
    };

    // IR Name Label
    irNameLabel.setText(audioProcessor.currentIRFile.getFileName(), juce::dontSendNotification);
    irNameLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(irNameLabel);

    setSize (400, 300);
}

LoaderAudioProcessorEditor::~LoaderAudioProcessorEditor()
{
}

//==============================================================================
void LoaderAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colours::darkgrey.darker());
    g.setColour (juce::Colours::white);
    g.setFont (15.0f);
    g.drawFittedText ("IR LOADER", getLocalBounds().removeFromTop(30), juce::Justification::centred, 1);
}

void LoaderAudioProcessorEditor::resized()
{
    auto area = getLocalBounds();
    area.removeFromTop(40);

    auto sliderArea = area.removeFromTop(150);
    auto sliderWidth = sliderArea.getWidth() / 3;

    auto inArea = sliderArea.removeFromLeft(sliderWidth);
    inputGainLabel.setBounds(inArea.removeFromTop(20));
    inputGainSlider.setBounds(inArea);

    auto mixArea = sliderArea.removeFromLeft(sliderWidth);
    mixLabel.setBounds(mixArea.removeFromTop(20));
    mixSlider.setBounds(mixArea);

    auto outArea = sliderArea;
    outputGainLabel.setBounds(outArea.removeFromTop(20));
    outputGainSlider.setBounds(outArea);

    loadButton.setBounds(area.removeFromTop(40).reduced(50, 5));
    irNameLabel.setBounds(area.removeFromTop(30));
}
