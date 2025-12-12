// PRO II LABS, P0
// Martin Tubío Suárez, m.tubio@udc.es
// Pedro Gómez Osorio, pedro.gomez.osorio@udc.es

#include <stdio.h>
#include "rational_struct.h"
//#include "rational_pointer.h"

int main()
{
    Rational r1, r2, r3, r4, suma;

    r1 = createRational(2, 7);
    r2 = createRational(6, 13);
    r3 = createRational(5, 3);

    suma = sum(r1, r2);
    printf("La suma es: %d/%d\n", numerator(suma), denominator(suma));
    suma = sum(r1, r3);
    printf("La suma es: %d/%d\n", numerator(suma), denominator(suma));
    suma = sum(r2, r3);
    printf("La suma es: %d/%d\n", numerator(suma), denominator(suma));

    return 0;
}
