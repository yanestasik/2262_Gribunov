#include <iostream>

class rational {
private:
    long long nom;
    unsigned long long denom;

public:
    rational() : nom(0), denom(1) {}
    rational(long long n) : nom(n), denom(1) {}
    rational(long long n, unsigned long long d) : nom(n), denom(d) {}
    rational(const rational &r) = default;

    void print() const {
        std::cout << nom << '/' << denom << '\n';
    }
};

int main() {
    rational a;
    rational b = 3;
    rational r(-2, 3);
    rational t = r;

    a.print();
    b.print();
    r.print();
    t.print();
}
