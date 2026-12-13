#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Fraction {
    ll num, den;

    Fraction(ll n = 0, ll d = 1) : num(n), den(d) { simplify(); }

    void simplify() {
        if (den < 0) {
            num = -num;
            den = -den;
        }
        ll g = gcd(abs(num), den);
        num /= g; den /= g;
    }

    Fraction operator+(const Fraction& o) { return Fraction(num * o.den + o.num * den, den * o.den); }
    Fraction operator-(const Fraction& o) { return Fraction(num * o.den - o.num * den, den * o.den); }
    Fraction operator*(const Fraction& o) { return Fraction(num * o.num, den * o.den); }
    Fraction operator/(const Fraction& o) { return Fraction(num * o.den, den * o.num); }
    bool operator==(const Fraction& o) { return num == o.num && den == o.den; }
    bool operator!=(const Fraction& o) { return !(*this == o); }
    bool operator==(ll n) { return den == 1 && num == n; }
    bool operator!=(ll n) { return !(*this == n); }
    bool isInt() { return den == 1; }
    ll toInt() { return num / den; }
};
