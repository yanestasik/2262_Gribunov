#include <iostream>
#include <vector>

int main() {
    std::vector<int> a(100);
    // std::vector b(100);
    std::vector<int> c(100, 0);
    std::vector d(100, 0);
    std::cout << a.size() << ' ' << c.size() << ' ' << d.size() << '\n';
}
