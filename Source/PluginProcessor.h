/*
  ==============================================================================

    This file was auto-generated!

    It contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "Audio/AllpassPhaserWithFeedback.h"


class AllpassPhaserAudioProcessor  : public AudioProcessor
{
public:
    //==============================================================================
    AllpassPhaserAudioProcessor();
    ~AllpassPhaserAudioProcessor();

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (AudioSampleBuffer&, MidiBuffer&) override;

    //==============================================================================
    AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const String getProgramName (int index) override;
    void changeProgramName (int index, const String& newName) override;

    //==============================================================================
    void getStateInformation (MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;
    
    //==============================================================================
    void setModulationRate();
    void setFeedbackLevel();
    void setDepthLevel();
    
    juce::AudioProcessorValueTreeState apvts;
    
private:

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    
    std::atomic<float>* modulationRateParam = nullptr;
    std::atomic<float>* feedbackParam = nullptr;
    std::atomic<float>* dryWetParam = nullptr;
    
    void updateParams();
    
    AllpassPhaserWithFeedback m_allpassPhaser;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AllpassPhaserAudioProcessor)
};
