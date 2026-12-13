#pragma once
#include <iostream>

class contents {
protected:
    double price;
    double fragility;

public:
    contents(double p, double f) : price(p), fragility(f) {}
    virtual ~contents() = default;

    virtual double delivery_price() {
        return 50 + 0.01 * price + 10 * fragility;
    }

    virtual void addr() {
        std::cout << "contents this = " << this
                  << ", &price = " << &price
                  << ", &fragility = " << &fragility << '\n';
    }
};
