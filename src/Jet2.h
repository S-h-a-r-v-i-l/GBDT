#pragma once
#include <string>
#include <format>

struct Jet2{
    double gradient = 0.0;
    double hessian = 0.0;

    const std::string toString(){
        return std::format("Gradient: {}, Hessian: {}", gradient, hessian);
    }

    Jet2& operator+=(const Jet2& rhs) {
        gradient += rhs.gradient;
        hessian += rhs.hessian;
        return *this;
    }

    Jet2 operator-(const Jet2& rhs) const {
        return {gradient - rhs.gradient, hessian - rhs.hessian};
    }
};

