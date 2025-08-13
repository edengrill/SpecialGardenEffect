#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class SpectralLensAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit SpectralLensAudioProcessorEditor(SpectralLensAudioProcessor&);
    ~SpectralLensAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    SpectralLensAudioProcessor& audioProcessor;
    
    juce::Slider warpIntensitySlider;
    juce::Slider animationSpeedSlider;
    juce::Slider dryWetBalanceSlider;
    juce::Slider outputGainSlider;
    
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> sliderAttachments;
    
    juce::Label latencyLabel;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SpectralLensAudioProcessorEditor)
};