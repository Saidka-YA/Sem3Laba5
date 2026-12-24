#pragma once

#include "WorldMap.h"

class CellPrinter {
public:
    virtual ~CellPrinter() = default;
    virtual void print(char symbol, const char* color) const = 0;
};

class TextPrinter : public CellPrinter {
public:
    void print(char symbol, const char* color) const;
};

class ColorPrinter : public CellPrinter {
public:
    void print(char symbol, const char* color) const;
};

class MapRenderer {
public:
    void render(const WorldMap& map, const CellPrinter& printer) const;
};
