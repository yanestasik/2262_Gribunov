#include <iostream>

class box {
private:
    double length, width, height;

public:
    box(double l, double w, double h)
        : length(l), width(w), height(h) {}

    double volume() const {
        return length * width * height;
    }

    double surface() const {
        return 2 * (length * width + length * height + width * height);
    }
};

int main() {
    box x(2, 3, 4);
    std::cout << x.volume() << ' ' << x.surface() << '\n';
    std::cout << sizeof(x) << '\n';
}
