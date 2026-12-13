#include <algorithm>
#include <vector>
#include "extbox.hpp"

int main() {
    box a(2, 2, 2), b(3, 4, 5), c(5, 5, 5), d(6, 5, 4);
    extbox e(5, 5, 5, 1), f(10, 6, 3, 1);
    extbox g(7, 6, 5, 1), h(8, 8, 8, 1);
    std::vector<box *> v = {&a, &b, &c, &d, &e, &f, &g, &h};

    std::sort(v.begin(), v.end(), [](box *x, box *y) {
        return x->volume() < y->volume();
    });

    for (box *x : v) {
        x->print();
        std::cout << "volume = " << x->volume() << '\n';
    }
}
