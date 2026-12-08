#include <iostream>

class box {
private:
    double length, width, height;
    static int count;

public:
    box(double l, double w, double h)
        : length(l), width(w), height(h) {}

    void addresses() const {
        std::cout << &length << ' ' << &width << ' '
                  << &height << ' ' << &count << '\n';
    }
};

int box::count = 0;

int main() {
    box *x = new box(2, 3, 4);
    static box y(1, 2, 3);
    box z(4, 5, 6);

    std::cout << "Heap: ";
    x->addresses();
    std::cout << "Static: ";
    y.addresses();
    std::cout << "Stack: ";
    z.addresses();

    delete x;
}
