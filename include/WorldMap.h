#pragma once

#include <vector>

#include "PerlinNoise.h"

using namespace std;

enum class Terrain { Sea, Desert, Plain, Forest, Mountain };

class WorldMap {
public:
    WorldMap(int width, int height, unsigned int seed);
    int width() const;
    int height() const;
    Terrain at(int x, int y) const;

private:
    double elevation(const PerlinNoise& noise, int x, int y) const;
    Terrain classify(double height) const;

    int width_;
    int height_;
    vector<Terrain> cells_;
};
