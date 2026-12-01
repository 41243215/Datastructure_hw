#ifndef POLYNOMIAL_H
#define POLYNOMIAL_H

#include "CircularListWithHeader.h"
#include <iostream>
#include <cmath>
#include <type_traits>

using namespace std;

template <class T>
struct Term{
    T coef;
    int exp;
};

template <class T>
class Polynomial{
public:
    Polynomial() = default;
    Polynomial& operator=(const Polynomial& p) = default;
    ~Polynomial() = default;
    Polynomial(const Polynomial& a) = default;

    friend istream& operator>>(istream& is, Polynomial& x){
        int n;
        if(!(is >> n)){
            return is;
        }
        if(n < 0){
            is.setstate(ios::failbit);
            return is;
        }

        Polynomial temp;
        int previousExponet = 0;

        for(int i = 0; i < n; i++){
            T c;
            int e;
            if(!(is >> c >> e)){
                return is;
            }
            if(c == 0 || e < 0 || (i > 0 && e >= previousExponet)){
                is.setstate(ios::failbit);
                return is;
            }

            temp.poly.InsertBack(Term<T>{c, e});
            previousExponet = e;
        }

        x = temp;
        return is;
    }

    friend ostream& operator<<(ostream& os, Polynomial& x){
        int n = 0;
        for(auto ai = x.poly.begin(); ai != x.poly.end(); ai++){
            n++;
        }

        os << n;
        for(auto ai = x.poly.begin(); ai != x.poly.end(); ai++){
            os << ' ' << ai->coef << ' ' << ai->exp;
        }

        return os;
    }

    ostream& PrintExpression(ostream& os) const{
        bool first = true;

        for(auto ai = poly.begin(); ai != poly.end(); ++ai){
            const T coefficient = ai->coef;
            const int exponent = ai->exp;
            const bool negative = coefficient < 0;

            if(negative){
                os << (first ? "-" : " - ");
            }
            else if(!first){
                os << " + ";
            }

            // Use an unsigned magnitude for integers so the smallest signed value can be printed.
            using Magnitude = conditional_t<is_integral_v<T>, unsigned long long, T>;
            const Magnitude value = static_cast<Magnitude>(coefficient);
            const Magnitude magnitude = negative ? Magnitude{0} - value : value;

            if(exponent == 0 || magnitude != 1){
                os << magnitude;
            }
            if(exponent > 0){
                os << 'x';
                if(exponent > 1){
                    os << '^' << exponent;
                }
            }

            first = false;
        }

        if(first){
            os << '0';
        }
        return os;
    }

    float Evaluate(float x) const{
        float result = 0;

        for(auto ai = poly.begin(); ai != poly.end(); ai++){
            result += ai->coef * pow(x, ai->exp);
        }

        return result;
    }

    Polynomial operator+(const Polynomial& b) const{
        Polynomial c;
        auto ai = poly.begin();
        auto bi = b.poly.begin();
        const auto aEnd = poly.end();
        const auto bEnd = b.poly.end();

        while (ai != aEnd && bi != bEnd){
            if(ai->exp == bi ->exp){
                T sum = ai->coef + bi->coef;
                if(sum != 0){
                    c.poly.InsertBack(Term<T>{sum, ai->exp});
                }
                ai++;
                bi++;
            }
            else if(ai->exp < bi->exp){
                c.poly.InsertBack(*bi);
                bi++;
            }
            else{
                c.poly.InsertBack(*ai);
                ai++;
            }
        }
        
        for(; ai != aEnd; ai++){
            c.poly.InsertBack(*ai);
        }
        for(; bi != bEnd; bi++){
            c.poly.InsertBack(*bi);
        }

        return c;
    }

    Polynomial operator-(const Polynomial& b) const{
        Polynomial c;
        auto ai = poly.begin();
        auto bi = b.poly.begin();
        const auto aEnd = poly.end();
        const auto bEnd = b.poly.end();

        while (ai != aEnd && bi != bEnd){
            if(ai->exp == bi ->exp){
                T difference = ai->coef - bi->coef;
                if(difference != 0){
                    c.poly.InsertBack(Term<T>{difference, ai->exp});
                }
                ai++;
                bi++;
            }
            else if(ai->exp < bi->exp){
                c.poly.InsertBack(Term<T>{-bi->coef, bi->exp});
                bi++;
            }
            else{
                c.poly.InsertBack(*ai);
                ai++;
            }
        }
        
        for(; ai != aEnd; ai++){
            c.poly.InsertBack(*ai);
        }
        for(; bi != bEnd; bi++){
            c.poly.InsertBack(Term<T>{-bi->coef, bi->exp});
        }

        return c;
    }

    Polynomial operator*(const Polynomial& b) const{
        Polynomial c;

        for(auto ai = poly.begin(); ai != poly.end(); ai++){
            Polynomial temp;

            for(auto bi = b.poly.begin(); bi != b.poly.end(); bi++){
                T coefficient = ai->coef * bi->coef;
                int exponent = ai->exp + bi->exp;

                if(coefficient != 0){
                    temp.poly.InsertBack(Term<T>{coefficient, exponent});
                }
            }

            c = c + temp;
        }

        return c;
    }

private:
    CircularListWithHeader<Term<T>> poly;
};

#endif