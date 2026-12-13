#pragma once
#include "extbox.hpp"
#include "contents.hpp"

class package : public extbox, public contents {
public:
    package(double l, double w, double h, double t, double p, double f)
        : extbox(l, w, h, t), contents(p, f) {}

    double delivery_price() override {
        return contents::delivery_price() + box::volume() * 0.1;
    }

    void addr() override {
        extbox::addr();
        contents::addr();
    }
};
