#pragma once
#include <vector>
#include <cmath>

inline std::vector<float> makeGaussianKernel(float sigma)
{
    std::size_t radius = static_cast<std::size_t>(std::max(1, (int)std::ceil(sigma * 3.0f)));
    std::size_t size = radius * 2 + 1;
    std::vector<float> kernel(size);
    float sum = 0.0f;

    for (std::size_t i = 0; i < size; ++i)
    {
        int x = static_cast<int>(i) - static_cast<int>(radius);
        float g = std::exp(-(x * x) / (2.0f * sigma * sigma));
        kernel[i] = g;
        sum += g;
    }
    for (auto &v : kernel)
        v /= sum;
    return kernel;
}

inline void convolve1D(std::vector<float> &data, std::size_t length, const std::vector<float> &kernel)
{
    std::vector<float> temp(length, 0.0f);
    std::size_t radius = kernel.size() / 2;
    for (std::size_t i = 0; i < length; ++i)
    {
        float acc = 0.0f;
        for (std::size_t k = 0; k < kernel.size(); ++k)
        {
            std::size_t idx = std::clamp(i + k - radius, static_cast<std::size_t>(0), length - 1);
            acc += data[idx] * kernel[k];
        }
        temp[i] = acc;
    }
    data.swap(temp);
}