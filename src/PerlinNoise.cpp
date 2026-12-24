#include "PerlinNoise.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <random>

using namespace std;

PerlinNoise::PerlinNoise(unsigned int seed) {
    array<int, 256> values{};
    iota(values.begin(), values.end(), 0);
    mt19937 generator(seed);
    shuffle(values.begin(), values.end(), generator);
    for (int i = 0; i < 512; ++i) {
        permutation_[i] = values[i % 256];
    }
}

double PerlinNoise::fade(double value) const {
    return value * value * value * (value * (value * 6.0 - 15.0) + 10.0);
}

double PerlinNoise::lerp(double from, double to, double amount) const {
    return from + amount * (to - from);
}

double PerlinNoise::gradient(int hash, double x, double y) const {
    switch (hash & 3) {
        case 0: return x + y;
        case 1: return -x + y;
        case 2: return x - y;
        default: return -x - y;
    }
}

double PerlinNoise::sample(double x, double y) const {
    const int cellX = static_cast<int>(floor(x)) & 255;
    const int cellY = static_cast<int>(floor(y)) & 255;
    x -= floor(x);
    y -= floor(y);

    const double u = fade(x);
    const double v = fade(y);
    const int a = permutation_[cellX] + cellY;
    const int b = permutation_[cellX + 1] + cellY;

    const double top = lerp(gradient(permutation_[a], x, y),
                            gradient(permutation_[b], x - 1.0, y), u);
    const double bottom = lerp(gradient(permutation_[a + 1], x, y - 1.0),
                               gradient(permutation_[b + 1], x - 1.0, y - 1.0), u);
    return lerp(top, bottom, v);
}
