#include "box.hpp"

int main() {
    box a(10, 8, 5);
    a.box::print();
    a.box::addr();
    std::cout << "volume = " << a.box::volume() << '\n';
    std::cout << "size = " << sizeof(a) << '\n';
}
