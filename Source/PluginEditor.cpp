#include "PluginProcessor.h"
#include "PluginEditor.h"

SpectralLensAudioProcessorEditor::SpectralLensAudioProcessorEditor(SpectralLensAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    // Sliders
    auto setupSlider = [this](juce::Slider& slider, const juce::String& suffix = "") {
        slider.setTextValueSuffix(suffix);
        slider.setSliderStyle(juce::Slider::LinearHorizontal);
        slider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 80, 20);
        addAndMakeVisible(slider);
    };
    
    setupSlider(amountSlider);
    setupSlider(motionSlider);
    setupSlider(mixSlider, "%");
    setupSlider(gainSlider, " dB");
    
    // Parameter attachments
    auto& state = audioProcessor.getState();
        
    sliderAttachments.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        state, "amount", amountSlider));
    sliderAttachments.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        state, "motion", motionSlider));
    sliderAttachments.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        state, "mix", mixSlider));
    sliderAttachments.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        state, "gain", gainSlider));
        
    // Latency display
    latencyLabel.setText("FFT Size: " + juce::String(SpectralLensAudioProcessor::fftSize) +
                        " | Latency: " + juce::String(SpectralLensAudioProcessor::fftSize - SpectralLensAudioProcessor::hopSize) +
                        " samples", juce::dontSendNotification);
    addAndMakeVisible(latencyLabel);
    
    setSize(400, 200);
}

SpectralLensAudioProcessorEditor::~SpectralLensAudioProcessorEditor()
{
}

void SpectralLensAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));
}

void SpectralLensAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(20);
    const int controlHeight = 24;
    const int spacing = 10;
    
    for (auto* slider : { &amountSlider, &motionSlider, &mixSlider, &gainSlider })
    {
        slider->setBounds(area.removeFromTop(controlHeight));
        area.removeFromTop(spacing);
    }
    
    latencyLabel.setBounds(area.removeFromBottom(controlHeight));
}