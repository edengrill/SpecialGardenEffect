#include "PluginProcessor.h"
#include "PluginEditor.h"

SpecialGardenEffectAudioProcessor::SpecialGardenEffectAudioProcessor()
    : AudioProcessor(BusesProperties()
                    .withInput("Input", juce::AudioChannelSet::stereo(), true)
                    .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      state(*this, nullptr, "Parameters",
            {
                std::make_unique<juce::AudioParameterFloat>("strength", "Strength", 0.0f, 1.0f, 0.5f),
                std::make_unique<juce::AudioParameterFloat>("motion", "Motion", 0.0f, 1.0f, 0.5f),
                std::make_unique<juce::AudioParameterFloat>("blend", "Blend", 0.0f, 1.0f, 0.5f),
                std::make_unique<juce::AudioParameterFloat>("gain", "Gain", -24.0f, 24.0f, 0.0f)
            })
{
    window.resize(fftSize);
    for (std::size_t i = 0; i < fftSize; ++i)
        window[i] = 0.5f * (1.0f - std::cos(2.0f * juce::MathConstants<float>::pi * i / (fftSize - 1)));
        
    magBuffer.resize(numBins * 4); // Store multiple frames for time-axis operations
    phaseBuffer.resize(numBins);
    outputBuffer.resize(fftSize * 2); // Extra space for overlap-add
    fftBuffer.resize(fftSize * 2); // Complex FFT buffer
}

SpecialGardenEffectAudioProcessor::~SpecialGardenEffectAudioProcessor()
{
}

void SpecialGardenEffectAudioProcessor::parameterChanged(const juce::String& parameterID, float newValue)
{
}

void SpecialGardenEffectAudioProcessor::prepareToPlay(double /*sampleRate*/, int /*samplesPerBlock*/)
{
    std::fill(outputBuffer.begin(), outputBuffer.end(), 0.0f);
}

void SpecialGardenEffectAudioProcessor::releaseResources()
{
}

void SpecialGardenEffectAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& /*midiMessages*/)
{
    juce::ScopedNoDenormals noDenormals;
    
    const int numSamples = buffer.getNumSamples();
    const int numChannels = buffer.getNumChannels();
    
    const float dryWetBalance = state.getParameter("blend")->getValue();
    const float gainDb = state.getParameter("gain")->getValue() * 48.0f - 24.0f;
    const float gainLinear = std::pow(10.0f, gainDb / 20.0f);
    
    // Process each channel
    for (int channel = 0; channel < numChannels; ++channel)
    {
        float* channelData = buffer.getWritePointer(channel);
        
        // Process in hop-sized chunks
        for (int sample = 0; sample < numSamples; sample += static_cast<int>(hopSize))
        {
            const auto remaining = std::min(hopSize, static_cast<std::size_t>(numSamples - sample));
            
            // Apply window and FFT
            std::fill(fftBuffer.begin(), fftBuffer.end(), 0.0f);
            for (std::size_t i = 0; i < remaining; ++i)
                fftBuffer[i] = channelData[sample + static_cast<int>(i)] * window[i];
                
            fft.performRealOnlyForwardTransform(fftBuffer.data());
            
            // Convert to magnitude/phase
            for (std::size_t bin = 0; bin < numBins; ++bin)
            {
                const float real = fftBuffer[bin * 2];
                const float imag = fftBuffer[bin * 2 + 1];
                const float mag = std::sqrt(real * real + imag * imag);
                const float phase = std::atan2(imag, real);
                
                // Store log-transformed magnitude with safety limit
                magBuffer[bin] = std::clamp(std::log1p(mag), -10.0f, 10.0f);
                phaseBuffer[bin] = phase;
            }
            
            // Process magnitudes as image
            processSpectralBlock(magBuffer, 4); // Process multiple frames
            
            // Reconstruct with processed magnitudes
            for (std::size_t bin = 0; bin < numBins; ++bin)
            {
                // Apply safety limit before exp transform
                const float logMag = std::clamp(magBuffer[bin], -10.0f, 10.0f);
                const float mag = std::exp(logMag) - 1.0f;
                const float phase = phaseBuffer[bin];
                
                fftBuffer[bin * 2] = mag * std::cos(phase);
                fftBuffer[bin * 2 + 1] = mag * std::sin(phase);
            }
            
            // Inverse FFT
            fft.performRealOnlyInverseTransform(fftBuffer.data());
            
            // Scale FFT output
            for (std::size_t i = 0; i < fftSize; ++i)
                fftBuffer[i] *= 1.0f / static_cast<float>(fftSize);
            
            // Overlap-add to output with safety limit
            for (std::size_t i = 0; i < fftSize; ++i)
                outputBuffer[i] = std::clamp(outputBuffer[i] + fftBuffer[i] * window[i], -1.0f, 1.0f);
                
            // Copy completed output
            for (std::size_t i = 0; i < remaining; ++i)
            {
                const float dry = channelData[sample + static_cast<int>(i)];
                const float wet = std::clamp(outputBuffer[i], -1.0f, 1.0f);
                channelData[sample + static_cast<int>(i)] = (dry * (1.0f - dryWetBalance) + wet * dryWetBalance) * gainLinear;
            }
            
            // Shift output buffer
            std::copy(outputBuffer.begin() + hopSize, outputBuffer.end(), outputBuffer.begin());
            std::fill(outputBuffer.end() - hopSize, outputBuffer.end(), 0.0f);
        }
    }
}

void SpecialGardenEffectAudioProcessor::processSpectralBlock(std::vector<float>& buffer, int numFrames)
{
    const std::size_t width = static_cast<std::size_t>(numFrames);
    const std::size_t height = numBins;
    warp(buffer, width, height);
}

void SpecialGardenEffectAudioProcessor::warp(std::vector<float>& data, std::size_t width, std::size_t height)
{
    const float warpIntensity = state.getParameter("strength")->getValue();
    const float animationSpeed = state.getParameter("motion")->getValue();
    
    warpTime += animationSpeed * 0.1f;
    std::vector<float> temp = data;
    
    for (std::size_t y = 0; y < height; ++y)
    {
        for (std::size_t x = 0; x < width; ++x)
        {
            // Generate displacement using Perlin noise
            float dx = noise.noise(static_cast<float>(x) * 0.1f + warpTime, 
                                 static_cast<float>(y) * 0.1f) * warpIntensity * static_cast<float>(width) * 0.25f;
            float dy = noise.noise(static_cast<float>(x) * 0.1f, 
                                 static_cast<float>(y) * 0.1f + warpTime) * warpIntensity * static_cast<float>(height) * 0.25f;
            
            // Sample with bilinear interpolation
            float sx = static_cast<float>(x) + dx;
            float sy = static_cast<float>(y) + dy;
            
            std::size_t x0 = static_cast<std::size_t>(std::floor(sx));
            std::size_t y0 = static_cast<std::size_t>(std::floor(sy));
            std::size_t x1 = x0 + 1;
            std::size_t y1 = y0 + 1;
            
            float fx = sx - static_cast<float>(x0);
            float fy = sy - static_cast<float>(y0);
            
            x0 = std::min(x0, width - 1);
            x1 = std::min(x1, width - 1);
            y0 = std::min(y0, height - 1);
            y1 = std::min(y1, height - 1);
            
            float v00 = data[y0 * width + x0];
            float v01 = data[y0 * width + x1];
            float v10 = data[y1 * width + x0];
            float v11 = data[y1 * width + x1];
            
            temp[y * width + x] = juce::jmap(fy,
                                           juce::jmap(fx, v00, v01),
                                           juce::jmap(fx, v10, v11));
        }
    }
    
    data = temp;
}

juce::AudioProcessorEditor* SpecialGardenEffectAudioProcessor::createEditor()
{
    return new juce::GenericAudioProcessorEditor(*this);
}

void SpecialGardenEffectAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto treeState = state.copyState();
    std::unique_ptr<juce::XmlElement> xml(treeState.createXml());
    copyXmlToBinary(*xml, destData);
}

void SpecialGardenEffectAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    if (xmlState.get() != nullptr)
        state.replaceState(juce::ValueTree::fromXml(*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new SpecialGardenEffectAudioProcessor();
}