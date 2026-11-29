#include "WaveSolver.hpp"
#include "Membrane.hpp"
#include <cmath>
#include <iostream>
#include "ResonanceCalculator.hpp"

double ResonanceCalculator::natural_frequency(double m, double n) const {

    if(m <= 0 || n <= 0){
        throw std::invalid_argument("invalid argument(s)");
    }

    double c = membrane.waveSpeed();

    double f = (c/2.0)*std::sqrt(std::pow((m/membrane.getLength()),2)+std::pow((n/membrane.getWidth()),2));

    return f;
}