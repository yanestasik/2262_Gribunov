#include <algorithm>
#include <iostream>
#include <iterator>
#include <list>
#include <set>
#include <stdexcept>
#include <vector>

template <typename T>
auto range(const T &container) {
    auto a = std::begin(container);
    auto b = std::end(container);
    if (a == b)
        throw std::invalid_argument("Empty container");

    auto p = std::minmax_element(a, b);
    return *p.second - *p.first;
}

int main() {
    std::vector v1 = {1, 2, 3, 4, 5};
    std::vector v2 = {1.1, 2.2, 3.3, 4.4, 5.5};
    std::set s1 = {1, 2, 3, 4, 5};
    std::set s2 = {1.1, 2.2, 3.3, 4.4, 5.5};
    std::list l1 = {1, 2, 3, 4, 5};
    std::list l2 = {1.1, 2.2, 3.3, 4.4, 5.5};

    std::cout << range(v1) << ' ' << range(v2) << '\n';
    std::cout << range(s1) << ' ' << range(s2) << '\n';
    std::cout << range(l1) << ' ' << range(l2) << '\n';
}
