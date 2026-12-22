#include <iostream>
#include <string>
#include <complex>

template <typename T>
T abs(T x) {
    return x < T{} ? -x : x;
}

template <typename T>
T min(T x, T y) {
    return y < x ? y : x;
}

template <typename T>
int sign(T x) {
    return (T{} < x) - (x < T{});
}

int main() {
    std::cout << ::abs<>(-5) << ' ' << ::min<>(2, 5) << ' '
              << ::sign(-5) << '\n';
    std::cout << ::abs<>(-2.5) << ' ' << ::min<>(1.5, 2.5) << ' '
              << ::sign(2.5) << '\n';

    std::string a = "cat", b = "dog";
    std::cout << ::min<>(a, b) << ' ' << ::sign(a) << '\n';
    // ::abs<>(a);

    std::complex<double> z(3, 4);
    // ::abs<>(z);
    // ::min<>(z, z);
    // ::sign(z);
    std::cout << std::abs(z) << '\n';
}
