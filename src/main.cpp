#include "MapRenderer.h"

#include <iostream>
#include <random>
#include <sstream>
#include <string>

using namespace std;

void printText(char symbol, const char*) {
    cout << symbol;
}

void printColor(char symbol, const char* color) {
    cout << color << symbol << "\033[0m";
}

int main() {
    cout << "Введите ширину (1–200) и высоту (1–100).\n"
         << "Можно добавить число для повтора карты и режим t или c (цвет).\n"
         << "Пример: 60 20 или 60 20 42 c\n> ";

    string line;
    if (!getline(cin, line)) return 0;

    istringstream input(line);
    int width, height;
    if (!(input >> width >> height) || width < 1 || width > 200 ||
        height < 1 || height > 100) {
        cerr << "Проверьте размеры карты.\n";
        return 1;
    }

    unsigned seed;
    if ((input >> ws).eof()) {
        seed = random_device{}();
    } else if (input.peek() == '-' || !(input >> seed)) {
        cerr << "Введите целое неотрицательное число для повтора карты.\n";
        return 1;
    }

    string mode = "t";
    input >> mode;
    string extra;
    if ((mode != "t" && mode != "c") || input >> extra) {
        cerr << "Выберите t для обычной карты или c для цветной.\n";
        return 1;
    }

    WorldMap map(width, height, seed);
    cout << "\nКарта " << width << " × " << height << "   Seed: " << seed << '\n';
    MapRenderer renderer;
    renderer.render(map, mode == "c" ? printColor : printText);
}
