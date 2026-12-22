#include <iostream>
#include <string>
#include <vector>

template <typename T, typename P>
std::vector<T> filter(const std::vector<T> &v, P pred) {
    std::vector<T> a;
    for (const T &x : v) {
        if (pred(x))
            a.push_back(x);
    }
    return a;
}

bool positive(double x) {
    return x > 0;
}

int main() {
    std::vector<int> a = {1, 2, 3, 4, 5};
    std::vector<double> b = {-2.5, 1.5, 0, 3.5};
    std::vector<std::string> c = {"cat", "hello", "dog", "world"};

    for (int x : filter(a, [](int x) { return x % 2 == 0; }))
        std::cout << x << ' ';
    std::cout << '\n';

    for (double x : filter(b, positive))
        std::cout << x << ' ';
    std::cout << '\n';

    for (const auto &x : filter(c, [](const std::string &x) {
             return x.size() > 3;
         }))
        std::cout << x << ' ';
    std::cout << '\n';
}
