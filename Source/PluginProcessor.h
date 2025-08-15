#pragma once
#include <JuceHeader.h>
#include "PerlinNoise.h"

class SpecialGardenEffectAudioProcessor : public juce::AudioProcessor, public juce::AudioProcessorValueTreeState::Listener
{
public:
    SpecialGardenEffectAudioProcessor();
    ~SpecialGardenEffectAudioProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& getState() { return state; }
    
    static constexpr std::size_t fftSize = 1024;
    static constexpr std::size_t hopSize = 256;
    static constexpr std::size_t numBins = fftSize / 2 + 1;

private:
    void parameterChanged(const juce::String& parameterID, float newValue) override;
    void processSpectralBlock(std::vector<float>& magBuffer, int numFrames);
    void warp(std::vector<float>& data, std::size_t width, std::size_t height);
    
    juce::AudioProcessorValueTreeState state;
    juce::dsp::FFT fft{10}; // 2^10 = 1024
    std::vector<float> window;
    std::vector<float> magBuffer;
    std::vector<float> phaseBuffer;
    std::vector<float> outputBuffer;
    std::vector<float> fftBuffer;
    
    PerlinNoise2D noise;
    float warpTime = 0.0f;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SpecialGardenEffectAudioProcessor)
};