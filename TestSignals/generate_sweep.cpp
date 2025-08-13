#include <cmath>
#include <fstream>
#include <vector>

int main()
{
    const double sampleRate = 48000.0;
    const double duration = 5.0;  // 5 seconds
    const int numSamples = static_cast<int>(sampleRate * duration);
    
    std::vector<float> samples(numSamples);
    
    // Generate logarithmic sweep from 20 Hz to 20 kHz
    const double startFreq = 20.0;
    const double endFreq = 20000.0;
    const double freqRatio = endFreq / startFreq;
    const double pi = 3.14159265358979323846;
    
    for (int i = 0; i < numSamples; ++i)
    {
        const double t = static_cast<double>(i) / sampleRate;
        const double phase = startFreq * duration / std::log(freqRatio) * 
            (std::pow(freqRatio, t / duration) - 1.0);
        samples[i] = std::sin(2.0 * pi * phase);
    }
    
    // Write WAV header
    std::ofstream file("sine_sweep.wav", std::ios::binary);
    
    // RIFF header
    file.write("RIFF", 4);
    int fileSize = 36 + numSamples * sizeof(short);
    file.write(reinterpret_cast<char*>(&fileSize), 4);
    file.write("WAVE", 4);
    
    // Format chunk
    file.write("fmt ", 4);
    int fmtSize = 16;
    file.write(reinterpret_cast<char*>(&fmtSize), 4);
    short audioFormat = 1; // PCM
    file.write(reinterpret_cast<char*>(&audioFormat), 2);
    short numChannels = 1; // mono
    file.write(reinterpret_cast<char*>(&numChannels), 2);
    int sampleRateInt = static_cast<int>(sampleRate);
    file.write(reinterpret_cast<char*>(&sampleRateInt), 4);
    int byteRate = sampleRateInt * numChannels * sizeof(short);
    file.write(reinterpret_cast<char*>(&byteRate), 4);
    short blockAlign = numChannels * sizeof(short);
    file.write(reinterpret_cast<char*>(&blockAlign), 2);
    short bitsPerSample = 16;
    file.write(reinterpret_cast<char*>(&bitsPerSample), 2);
    
    // Data chunk
    file.write("data", 4);
    int dataSize = numSamples * sizeof(short);
    file.write(reinterpret_cast<char*>(&dataSize), 4);
    
    // Write audio samples
    for (float sample : samples)
    {
        short pcm = static_cast<short>(sample * 32767.0f);
        file.write(reinterpret_cast<char*>(&pcm), sizeof(short));
    }
    
    file.close();
    return 0;
}