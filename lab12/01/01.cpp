#include <iostream>

class box {
private:
    double length, width, height;

public:
    box(double l, double w, double h)
        : length(l), width(w), height(h) {}
};

int main() {
    box x(2, 3, 4);
    std::cout << sizeof(x) << '\n';
}
