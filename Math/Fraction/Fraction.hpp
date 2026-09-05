#pragma once

template<typename T>
struct Fraction {
    T num, den;
    Fraction(T num, T den): num(num), den(den) {
        if(num == 0) this->den = 1;
        else {
            T g = gcd_t(num, den);
            this->num /= g;
            this->den /= g;
        }
    }

    Fraction operator+(const Fraction &a) { return Fraction(num*a.den + den*a.num, den*a.den); }
    bool operator<(const Fraction &a) const { return num*a.den < den*a.num; }
    bool operator>(const Fraction &a) const { return num*a.den > den*a.num; }
    bool operator==(const Fraction &a) const { return num*a.den == den*a.num; }
    bool operator!=(const Fraction &a) const { return !(num*a.den == den*a.num); }

private:
    T gcd_t(T a, T b) {
        if(a < 0) a = -a;
        if(b < 0) b = -b;
        while(b != 0) {
            T r = a % b;
            a = b;
            b = r;
        }
        return a;
    }
};