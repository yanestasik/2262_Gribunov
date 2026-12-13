#include <typeinfo>
#include <vector>
#include "package.hpp"

int main() {
    box a(2, 3, 4), b(4, 5, 6);
    extbox c(5, 5, 5, 1), d(7, 6, 5, 1), e(6, 6, 6, 1);
    package f(10, 6, 3, 1, 200, 2);
    std::vector<box *> v = {&a, &b, &c, &d, &e, &f};

    int n = 0, m = 0, k = 0;
    for (box *x : v) {
        if (typeid(*x) == typeid(box))
            n++;
        else if (typeid(*x) == typeid(extbox))
            m++;
        else if (typeid(*x) == typeid(package))
            k++;
    }

    std::cout << "box: " << n << '\n';
    std::cout << "extbox: " << m << '\n';
    std::cout << "package: " << k << '\n';
}
