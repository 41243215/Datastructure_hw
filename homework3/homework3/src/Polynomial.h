#ifndef POLYNOMIAL_H
#define POLYNOMIAL_H

#include "CircularListWithHeader.h"

template <class T>
struct Term{
    T coef;
    int exp;
};

template <class T>
class Polynomial{
public:
    Polynomial() = default;

private:
    CircularListWithHeader<Term<T>> poly;
};

#endif