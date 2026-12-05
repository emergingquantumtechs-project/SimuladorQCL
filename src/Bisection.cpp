
#include <iostream>
#include <functional>
#include <cmath>
#include <stdexcept>

using namespace std;

double bisection(
    function<double(double)> functionToEvaluate,
    double a,
    double b,
    double tolerance,
    int maxIterations
){

    // Validar los parametros
    if (a >= b || tolerance <= 0.0 || maxIterations <= 0){

        throw invalid_argument("Parametros invalidos para biseccion.");
    }

    // Evaluar la funcion en los extremos
    double fa = functionToEvaluate(a);
    double fb = functionToEvaluate(b);

    // Comprobar que los resultados sean finitos
    if (!isfinite(fa) || !isfinite(fb)){

        throw runtime_error("La funcion produjo valores no validos.");
    }

    // Comprobar si algun extremo ya es una raiz
    if (fa == 0.0) return a;
    if (fb == 0.0) return b;

    // Comprobar que exista un cambio de signo
    if (signbit(fa) == signbit(fb)){

        throw invalid_argument("El intervalo no contiene un cambio de signo.");
    }

    // Proceso de biseccion
    for (int iteration = 0; iteration < maxIterations; iteration++){

        double midpoint = (a + b) / 2.0;

        double fm = functionToEvaluate(midpoint);

        if (!isfinite(fm)){

            throw runtime_error("La funcion produjo un valor no valido.");
        }

        // Comprobar si encontramos una raiz exacta
        if (fm == 0.0){

            return midpoint;
        }

        // Comprobar la tolerancia del intervalo
        if ((b - a) / 2.0 <= tolerance){

            return midpoint;
        }

        // Actualizar el intervalo
        if (signbit(fa) != signbit(fm)){

            b = midpoint;
            fb = fm;

        } 
        else{

            a = midpoint;
            fa = fm;
        }
    }

    throw runtime_error("Biseccion alcanzo el maximo de iteraciones.");
}
