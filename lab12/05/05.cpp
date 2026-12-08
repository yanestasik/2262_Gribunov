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
    box a(2, 3, 4), b(1, 2, 3);
    box *x = &a, *y = &b;

    x = y;
    std::cout << (x == y) << ' ' << a.volume() << '\n';

    x = &a;
    *x = *y;
    std::cout << (x == y) << ' ' << a.volume() << '\n';
}
