#include <iostream>

template <int N, typename T>
constexpr inline T ipow(T x) {
    static_assert(N > 0, "N must be positive");
    if constexpr (N == 1)
        return x;
    else if constexpr (N % 2 == 0)
        return ipow<N / 2>(x * x);
    else
        return ipow<N / 2>(x * x) * x;
}

template <typename T>
constexpr inline T ipow(int n, T x) {
    if (n == 1)
        return x;
    if (n % 2 == 0)
        return ipow(n / 2, x * x);
    return ipow(n / 2, x * x) * x;
}

int main() {
    int n;
    std::cin >> n;
    if (n < 1)
        return 1;

    constexpr double x = ipow<5>(2.0);
    std::cout << x << '\n';
    std::cout << ipow(n, 2.0) << '\n';
}
