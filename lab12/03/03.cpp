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
    box *x = new box(2, 3, 4);
    box *y = new box(1, 2, 3);

    std::cout << x->volume() << ' ' << x->surface() << '\n';
    std::cout << y->volume() << ' ' << y->surface() << '\n';

    delete x;
    delete y;
}
