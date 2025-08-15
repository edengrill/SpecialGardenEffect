#include "PluginProcessor.h"
#include "PluginEditor.h"

SpecialGardenEffectAudioProcessorEditor::SpecialGardenEffectAudioProcessorEditor(SpecialGardenEffectAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    // Sliders
    auto setupSlider = [this](juce::Slider& slider, const juce::String& suffix = "") {
        slider.setTextValueSuffix(suffix);
        slider.setSliderStyle(juce::Slider::LinearHorizontal);
        slider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 80, 20);
        addAndMakeVisible(slider);
    };
    
    setupSlider(warpIntensitySlider);
    setupSlider(animationSpeedSlider);
    setupSlider(dryWetBalanceSlider, "%");
    setupSlider(outputGainSlider, " dB");
    
    // Parameter attachments
    auto& state = audioProcessor.getState();
        
    sliderAttachments.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        state, "strength", warpIntensitySlider));
    sliderAttachments.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        state, "speed", animationSpeedSlider));
    sliderAttachments.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        state, "blend", dryWetBalanceSlider));
    sliderAttachments.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        state, "gain", outputGainSlider));
        
    // Latency display
    latencyLabel.setText("FFT Size: " + juce::String(SpecialGardenEffectAudioProcessor::fftSize) +
                        " | Latency: " + juce::String(SpecialGardenEffectAudioProcessor::fftSize - SpecialGardenEffectAudioProcessor::hopSize) +
                        " samples", juce::dontSendNotification);
    addAndMakeVisible(latencyLabel);
    
    setSize(400, 200);
}

SpecialGardenEffectAudioProcessorEditor::~SpecialGardenEffectAudioProcessorEditor()
{
}

void SpecialGardenEffectAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
}

void SpecialGardenEffectAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(20);
    const int controlHeight = 24;
    const int spacing = 10;
    
    for (auto* slider : { &warpIntensitySlider, &animationSpeedSlider, &dryWetBalanceSlider, &outputGainSlider })
    {
        slider->setBounds(area.removeFromTop(controlHeight));
        area.removeFromTop(spacing);
    }
    
    latencyLabel.setBounds(area.removeFromBottom(controlHeight));
}