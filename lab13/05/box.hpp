#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;
public:
    box(double l, double w, double h) :
        length(l), width(w), height(h){
    }
    virtual double volume();
    virtual ~box() = default;
    double surface();
    virtual void print();
    virtual void addr();
};

inline double box::volume() {
    return length*width*height;    
}

inline double box::surface(){
    return 2*(length*width + length*height + width*height);
}

inline void box::print() {
    std::cout << "length = " << length 
              << ", width = " << width 
              << ", height = " << height << std::endl;
}

inline void box::addr() {
    std::cout << "this = " << this 
              << ", &length = " << &length 
              << ", &width = " << &width 
              << ", &height = " << &height << std::endl;
}
