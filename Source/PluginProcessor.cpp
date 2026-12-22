/*
  ==============================================================================

    This file was auto-generated!

    It contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"


//==============================================================================
AllpassPhaserAudioProcessor::AllpassPhaserAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", AudioChannelSet::stereo(), true)
                     #endif
                       )
#endif
, apvts(*this, nullptr, "PARAMS", createParameterLayout())
{
    modulationRateParam = apvts.getRawParameterValue("modulationRate");
    feedbackParam = apvts.getRawParameterValue("feedback");
    dryWetParam = apvts.getRawParameterValue("dryWet");
}

juce::AudioProcessorValueTreeState::ParameterLayout AllpassPhaserAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{ "modulationRate", 1 }, "Modulation Rate",
        juce::NormalisableRange<float>(1.f, 1000.f, 1.f, 0.25f), 10.f));
    
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{ "feedback", 1 }, "Feedback",
        juce::NormalisableRange<float>(0.f, 0.99f, 0.01f), 0.f));
    
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{ "dryWet", 1 }, "Dry/Wet",
        juce::NormalisableRange<float>(0.f, 1.f, 0.01f), 1.f));

    return layout;
}

AllpassPhaserAudioProcessor::~AllpassPhaserAudioProcessor()
{
}

//==============================================================================
const String AllpassPhaserAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool AllpassPhaserAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool AllpassPhaserAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

double AllpassPhaserAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int AllpassPhaserAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int AllpassPhaserAudioProcessor::getCurrentProgram()
{
    return 0;
}

void AllpassPhaserAudioProcessor::setCurrentProgram (int index)
{
}

const String AllpassPhaserAudioProcessor::getProgramName (int index)
{
    return {};
}

void AllpassPhaserAudioProcessor::changeProgramName (int index, const String& newName)
{
}

//==============================================================================
void AllpassPhaserAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    m_allpassPhaser.prepareToPlay(samplesPerBlock, sampleRate);
}

void AllpassPhaserAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool AllpassPhaserAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    if (layouts.getMainOutputChannelSet() != AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void AllpassPhaserAudioProcessor::processBlock (AudioSampleBuffer& buffer, MidiBuffer& midiMessages)
{
    this->updateParams();
    m_allpassPhaser.processBlock(buffer);
}

//==============================================================================
bool AllpassPhaserAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

AudioProcessorEditor* AllpassPhaserAudioProcessor::createEditor()
{
    return new AllpassPhaserAudioProcessorEditor (*this);
}

//==============================================================================
void AllpassPhaserAudioProcessor::getStateInformation (MemoryBlock& destData)
{
    if (const auto xml = apvts.copyState().createXml())
        copyXmlToBinary(*xml, destData);
}

void AllpassPhaserAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    if (const auto xml = getXmlFromBinary(data, sizeInBytes))
        if (xml->hasTagName(apvts.state.getType()))
            apvts.replaceState(juce::ValueTree::fromXml(*xml));
}

//==============================================================================
// This creates new instances of the plugin..
AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new AllpassPhaserAudioProcessor();
}

//==============================================================================

void AllpassPhaserAudioProcessor::updateParams()
{
    setModulationRate();
    setFeedbackLevel();
    setDepthLevel();
}

void AllpassPhaserAudioProcessor::setModulationRate()
{
    m_allpassPhaser.setModulationRate(modulationRateParam->load(std::memory_order_relaxed));
}

void AllpassPhaserAudioProcessor::setFeedbackLevel()
{
    m_allpassPhaser.setFeedbackLevel(feedbackParam->load(std::memory_order_relaxed));
}

void AllpassPhaserAudioProcessor::setDepthLevel()
{
    m_allpassPhaser.setDepthLevel(dryWetParam->load(std::memory_order_relaxed));
}

