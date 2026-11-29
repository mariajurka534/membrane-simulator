#pragma once // it tells the compiler to 
// include a header file only once per compilation
// regardless how many times it is referencedd by #include
#include <vector>
#include <stdexcept>
#include "Membrane.hpp"


class ResonanceCalculator{

    private:

    double m;
    double n;
    Membrane& membrane;
    
    public:

    double natural_frequency(double m, double n) const;

    
    ResonanceCalculator(Membrane& membrane)
        : membrane(membrane)
        {
            if(m <= 0 || n < 0){
            throw std::invalid_argument("invalid argument(s)");
        }
    }




};