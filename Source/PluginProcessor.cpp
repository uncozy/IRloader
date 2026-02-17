#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
LoaderAudioProcessor::LoaderAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ),
#endif
       apvts (*this, nullptr, "Parameters", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout LoaderAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add(std::make_unique<juce::AudioParameterFloat>("Input", "Input Gain", juce::NormalisableRange<float>(-60.0f, 12.0f, 0.1f, 1.0f), 0.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("Output", "Output Gain", juce::NormalisableRange<float>(-60.0f, 12.0f, 0.1f, 1.0f), 0.0f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("Mix", "Dry/Wet Mix", juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f, 1.0f), 100.0f));

    return layout;
}

LoaderAudioProcessor::~LoaderAudioProcessor()
{
}

//==============================================================================
const juce::String LoaderAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool LoaderAudioProcessor::acceptsMidi() const
{
    return false;
}

bool LoaderAudioProcessor::producesMidi() const
{
    return false;
}

bool LoaderAudioProcessor::isMidiEffect() const
{
    return false;
}

double LoaderAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int LoaderAudioProcessor::getNumPrograms()
{
    return 1;
}

int LoaderAudioProcessor::getCurrentProgram()
{
    return 0;
}

void LoaderAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String LoaderAudioProcessor::getProgramName (int index)
{
    return {};
}

void LoaderAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void LoaderAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = samplesPerBlock;
    spec.numChannels = getTotalNumOutputChannels();
    
    convolution.prepare(spec);
    updateConvolution();
}

void LoaderAudioProcessor::updateConvolution()
{
    if (currentIRFile.existsAsFile())
    {
        loadImpulseResponse(currentIRFile);
    }
    else
    {
        // Default IR path from previous working session
        juce::File defaultIR ("/Users/quack/Documents/IR/York Audio MES 412 OS v2.00/YA MES 412 OS-V2/44.1k (Kemper, Mooer, Yamaha, etc.)/Mixes/YA MES 412 OS Mix 01.wav");
        if (defaultIR.existsAsFile())
        {
            loadImpulseResponse(defaultIR);
        }
    }
}

void LoaderAudioProcessor::loadImpulseResponse (const juce::File& file)
{
    if (file.existsAsFile())
    {
        currentIRFile = file;
        convolution.loadImpulseResponse(file, 
                                        juce::dsp::Convolution::Stereo::yes, 
                                        juce::dsp::Convolution::Trim::yes, 
                                        0);
    }
}

void LoaderAudioProcessor::releaseResources()
{
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool LoaderAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    return true;
}
#endif

void LoaderAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    float inputGain = juce::Decibels::decibelsToGain(apvts.getRawParameterValue("Input")->load());
    float outputGain = juce::Decibels::decibelsToGain(apvts.getRawParameterValue("Output")->load());
    float mix = *apvts.getRawParameterValue("Mix") / 100.0f;

    // Create Dry Copy
    juce::AudioBuffer<float> dryBuffer;
    dryBuffer.makeCopyOf(buffer);

    buffer.applyGain(inputGain);

    // Process Convolution
    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> context (block);
    convolution.process(context);

    buffer.applyGain(outputGain);

    // Mix Dry/Wet
    for (int channel = 0; channel < totalNumInputChannels; ++channel)
    {
        auto* wetData = buffer.getWritePointer (channel);
        auto* dryData = dryBuffer.getReadPointer (channel);

        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
        {
            wetData[sample] = (dryData[sample] * (1.0f - mix)) + (wetData[sample] * mix);
        }
    }
}

//==============================================================================
bool LoaderAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* LoaderAudioProcessor::createEditor()
{
    return new LoaderAudioProcessorEditor (*this);
}

//==============================================================================
void LoaderAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    xml->setAttribute("irFilePath", currentIRFile.getFullPathName());
    copyXmlToBinary (*xml, destData);
}

void LoaderAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState.get() != nullptr)
    {
        if (xmlState->hasTagName (apvts.state.getType()))
        {
            apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
            if (xmlState->hasAttribute("irFilePath"))
            {
                juce::File file (xmlState->getStringAttribute("irFilePath"));
                loadImpulseResponse(file);
            }
        }
    }
}

//==============================================================================
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new LoaderAudioProcessor();
}
