#include "MapRenderer.h"

#include <iostream>
#include <random>
#include <sstream>
#include <string>

using namespace std;

int main() {
    cout << "Введите ширину (1–200) и высоту (1–100).\n"
         << "Можно добавить число для повтора карты и режим t или c (цвет).\n"
         << "Пример: 60 20 или 60 20 42 c\n> ";

    string line;
    if (!getline(cin, line)) return 0;

    istringstream input(line);
    int width, height;
    if (!(input >> width >> height) || width < 1 || width > 500 ||
        height < 1 || height > 500) {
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
    if (mode == "c") {
        renderer.render(map, ColorPrinter());
    } else {
        renderer.render(map, TextPrinter());
    }
}
