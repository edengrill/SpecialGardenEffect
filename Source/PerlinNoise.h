#pragma once
#include <cmath>
#include <numeric>
#include <random>
#include <vector>

struct PerlinNoise2D
{
    std::vector<std::size_t> p;

    PerlinNoise2D(unsigned int seed = 2025)
    {
        p.resize(256);
        std::iota(p.begin(), p.end(), 0);
        std::default_random_engine engine(seed);
        std::shuffle(p.begin(), p.end(), engine);
        p.insert(p.end(), p.begin(), p.end());
    }

    float noise(float x, float y) const
    {
        std::size_t X = static_cast<std::size_t>(std::floor(x)) & 255;
        std::size_t Y = static_cast<std::size_t>(std::floor(y)) & 255;

        x -= std::floor(x);
        y -= std::floor(y);

        float u = fade(x);
        float v = fade(y);

        std::size_t aa = p[p[X] + Y];
        std::size_t ab = p[p[X] + Y + 1];
        std::size_t ba = p[p[X + 1] + Y];
        std::size_t bb = p[p[X + 1] + Y + 1];

        float res = lerp(v,
                         lerp(u, grad(aa, x, y), grad(ba, x - 1, y)),
                         lerp(u, grad(ab, x, y - 1), grad(bb, x - 1, y - 1)));
        return res;
    }

private:
    static float fade(float t) { return t * t * t * (t * (t * 6 - 15) + 10); }
    static float lerp(float t, float a, float b) { return a + t * (b - a); }
    static float grad(std::size_t hash, float x, float y)
    {
        std::size_t h = hash & 7;
        float u = h < 4 ? x : y;
        float v = h < 4 ? y : x;
        return ((h & 1) ? -u : u) + ((h & 2) ? -v : v);
    }
};