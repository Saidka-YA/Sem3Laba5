#pragma once

#include <array>

using namespace std;

class PerlinNoise {
public:
    explicit PerlinNoise(unsigned int seed);
    double sample(double x, double y) const;

private:
    array<int, 512> permutation_;

    double fade(double value) const;
    double lerp(double from, double to, double amount) const;
    double gradient(int hash, double x, double y) const;
};
