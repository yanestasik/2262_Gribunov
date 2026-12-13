#include <iostream>
#include "extbox.hpp"

int main(){
    box a(10,8,5);
    extbox b(10,8,5,2);
    box *x = new box(10,8,5);
    extbox *y = new extbox(10,8,5,2);
    std::cout << "&a = " << &a << " size = " << sizeof(a) << std::endl;        
    a.addr();
    std::cout << "&b = " << &b << " size = " << sizeof(b) << std::endl;
    b.addr();
    std::cout << "x = " << x << " size = " << sizeof(*x) << std::endl;
    x->addr();
    std::cout << "y = " << y << " size = " << sizeof(*y) << std::endl;
    y->addr();
    std::cout << "a.volume = " << a.volume() << std::endl;
    std::cout << "b.volume = " << b.volume() << std::endl;
    std::cout << "x->volume = " << x->volume() << std::endl;
    std::cout << "y->volume = " << y->volume() << std::endl;
    delete x;
    delete y;
    return 0;
}
