#include "WorldMap.h"

#include <algorithm>

using namespace std;

double WorldMap::elevation(const PerlinNoise& noise, int x, int y) const {
    double total = 0.0;
    double amplitude = 1.0;
    double frequency = 0.065;
    double weight = 0.0;
    for (int octave = 0; octave < 4; ++octave) {
        total += amplitude * noise.sample((x + 0.37) * frequency,
                                          (y + 0.73) * frequency);
        weight += amplitude;
        amplitude *= 0.5;
        frequency *= 2.0;
    }
    return total / weight;
}

Terrain WorldMap::classify(double height) const {
    if (height < 0.30) return Terrain::Sea;
    if (height < 0.42) return Terrain::Desert;
    if (height < 0.59) return Terrain::Plain;
    if (height < 0.76) return Terrain::Forest;
    return Terrain::Mountain;
}

WorldMap::WorldMap(int width, int height, unsigned int seed)
    : width_(width), height_(height), cells_(width * height) {
    PerlinNoise noise(seed);
    vector<double> heights(cells_.size());
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            heights[y * width_ + x] = elevation(noise, x, y);
        }
    }

    const auto [lowest, highest] = minmax_element(heights.begin(), heights.end());
    const double range = *highest - *lowest;
    for (size_t i = 0; i < cells_.size(); ++i) {
        const double normalized = range == 0.0 ? 0.5
            : (heights[i] - *lowest) / range;
        cells_[i] = classify(normalized);
    }
}

int WorldMap::width() const { return width_; }
int WorldMap::height() const { return height_; }
Terrain WorldMap::at(int x, int y) const { return cells_[y * width_ + x]; }
