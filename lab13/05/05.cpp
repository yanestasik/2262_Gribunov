#include "extbox.hpp"

int main() {
    box a(10, 8, 5);
    extbox b(10, 6, 3, 1);
    box *x = new box(10, 8, 5);
    box *y = new extbox(10, 6, 3, 1);

    std::cout << "box size = " << sizeof(a) << '\n';
    std::cout << "extbox size = " << sizeof(b) << '\n';
    a.addr();
    b.addr();
    x->addr();
    y->addr();

    std::cout << "x->volume = " << x->volume() << '\n';
    std::cout << "y->volume = " << y->volume() << '\n';
    delete x;
    delete y;
}
