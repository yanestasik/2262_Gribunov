#include <iostream>
#include "extbox.hpp"

int main(){
    box *x = new box(10,8,5);
    box *y = new extbox(10,6,3,1);
    std::cout << "x = " << x << " size = " << sizeof(*x) << std::endl;
    x->addr();
    std::cout << "y = " << y << " size = " << sizeof(*y) << std::endl;
    y->addr();
    std::cout << "x->volume = " << x->volume() << std::endl;
    std::cout << "y->volume = " << y->volume() << std::endl;
    delete x;
    delete static_cast<extbox *>(y);
    return 0;
}
