#include <iostream>
#include <string>
#include <vector>

template <typename T>
class numerator {
private:
    int id;
    T value;

public:
    static int count;

    numerator(T x) : id(count++), value(x) {}

    numerator(const numerator &x) : numerator(x.value) {}

    numerator &operator=(const numerator &x) {
        value = x.value;
        return *this;
    }

    int getid() const {
        return id;
    }

    const T &getval() const {
        return value;
    }
};

template <typename T>
int numerator<T>::count = 0;

int main() {
    numerator x = 10, y = 20;
    numerator a = 1.5, b = 2.5;
    numerator c = std::string("cat"), d = std::string("dog");

    std::cout << "x " << x.getid() << ' ' << x.getval() << '\n';
    std::cout << "y " << y.getid() << ' ' << y.getval() << '\n';
    std::cout << "double " << a.getid() << ' ' << b.getid() << '\n';
    std::cout << "string " << c.getid() << ' ' << d.getid() << '\n';

    std::vector<numerator<int>> v = {5, 4, 3, 2, 1};
    for (const auto &z : v)
        std::cout << z.getid() << ' ' << z.getval() << '\n';
}
