#include "package.hpp"

int main() {
    package a(10, 6, 3, 1, 200, 2);
    package *p = new package(10, 6, 3, 1, 200, 2);

    std::cout << "stack: " << &a << '\n';
    a.addr();
    std::cout << "heap: " << p << '\n';
    p->addr();
    std::cout << "size = " << sizeof(a) << '\n';

    box *x = p;
    extbox *y = p;
    contents *z = p;
    std::cout << "box * = " << x << '\n';
    std::cout << "extbox * = " << y << '\n';
    std::cout << "contents * = " << z << '\n';
    std::cout << "delivery = " << z->delivery_price() << '\n';

    delete p;
}
