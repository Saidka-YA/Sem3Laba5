#pragma once

#include "WorldMap.h"

class MapRenderer {
public:
    using Writer = void (*)(char symbol, const char* color);

    void render(const WorldMap& map, Writer write) const;
};
