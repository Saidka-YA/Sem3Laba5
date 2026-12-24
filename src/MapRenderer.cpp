#include "MapRenderer.h"

#include <iostream>
#include <string>

using namespace std;

void TextPrinter::print(char symbol, const char*) const {
    cout << symbol;
}

void ColorPrinter::print(char symbol, const char* color) const {
    cout << color << symbol << "\033[0m";
}

void MapRenderer::render(const WorldMap& map, const CellPrinter& printer) const {
    struct Style {
        char symbol;
        const char* color;
        const char* name;
    };

    const Style styles[] = {
        {'~', "\033[94m", "море"},
        {':', "\033[93m", "пустыня"},
        {'.', "\033[92m", "равнина"},
        {'T', "\033[32m", "лес"},
        {'^', "\033[97m", "горы"}
    };

    const string border = "+" + string(map.width(), '-') + "+\n";
    cout << border;
    for (int y = 0; y < map.height(); ++y) {
        cout << '|';
        for (int x = 0; x < map.width(); ++x) {
            const Style& style = styles[static_cast<int>(map.at(x, y))];
            printer.print(style.symbol, style.color);
        }
        cout << "|\n";
    }
    cout << border;

    for (const Style& style : styles) {
        printer.print(style.symbol, style.color);
        cout << ' ' << style.name << "  ";
    }
    cout << '\n';
}
