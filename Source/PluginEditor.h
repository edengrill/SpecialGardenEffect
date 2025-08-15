#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class SpecialGardenEffectAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit SpecialGardenEffectAudioProcessorEditor(SpecialGardenEffectAudioProcessor&);
    ~SpecialGardenEffectAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    SpecialGardenEffectAudioProcessor& audioProcessor;
    
    juce::Slider warpIntensitySlider;
    juce::Slider animationSpeedSlider;
    juce::Slider dryWetBalanceSlider;
    juce::Slider outputGainSlider;
    
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> sliderAttachments;
    
    juce::Label latencyLabel;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SpecialGardenEffectAudioProcessorEditor)
};