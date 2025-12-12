// PRO II LABS, P0
// Martin Tubío Suárez, m.tubio@udc.es
// Pedro Gómez Osorio, pedro.gomez.osorio@udc.es

#include "rational_struct.h"

Rational createRational(int n, int d)
{
    Rational aux;
    aux.num = n;
    aux.den = d;
    return aux;
}

int numerator(Rational r)
{
    return r.num;
}

int denominator(Rational r)
{
    return r.den;
}

Rational sum(Rational r1, Rational r2)
{
    Rational aux;
    aux.num = (r1.num * r2.den) + (r1.den * r2.num);
    aux.den = r1.den * r2.den;
    return aux;
}