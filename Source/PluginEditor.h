#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================
/**
*/
class LoaderAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    LoaderAudioProcessorEditor (LoaderAudioProcessor&);
    ~LoaderAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    LoaderAudioProcessor& audioProcessor;

    juce::Slider inputGainSlider, outputGainSlider, mixSlider;
    juce::Label inputGainLabel, outputGainLabel, mixLabel;

    juce::TextButton loadButton { "Load Impulse Response" };
    juce::Label irNameLabel;

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<SliderAttachment> inputGainAttachment, outputGainAttachment, mixAttachment;

    std::unique_ptr<juce::FileChooser> fileChooser;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LoaderAudioProcessorEditor)
};
