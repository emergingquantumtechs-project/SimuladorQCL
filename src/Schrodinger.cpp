#include <vector>
#include <functional>
#include <cmath>
#include <cstddef>

using namespace std;

vector<double> euler(
    double initialX,
    double initialY,
    double initialDerivative,
    double stepSize,
    double finalX,
    function<double(double, double)> equation
);

vector<double> leapfrog(
    double initialX,
    double initialY,
    double initialVelocity,
    double stepSize,
    double finalX,
    function<double(double, double)> f
);

vector<double> numerov(
    double initialX,
    double initialY,
    double nextY,
    double stepSize,
    double finalX,
    function<double(double)> f
);

//********************************************/
//*           *Funciones auxiliares*          *
//********************************************/

// Indice del potencial que corresponde a la posicion x.
// Si x cae fuera del arreglo, se usa el extremo mas cercano.

static size_t getPotentialIndex(double position, const vector<double>& x, double dx){

    long index = lround((position - x.front()) / dx);

    if (index < 0){

            index = 0;
        }

    if (index >= static_cast<long>(x.size())){

            index = static_cast<long>(x.size()) - 1;
        }

    return static_cast<size_t>(index);
}

// Coeficiente de la ecuacion de Schrodinger:
// psi''(x) = [2m/hbar^2] * [V(x) - E] * psi(x)

static double schrodingerCoefficient(
    double position,
    const vector<double>& x,
    const vector<double>& potential,
    double effectiveMass,
    double energy,
    double hbar,
    double dx
){

    size_t index = getPotentialIndex(position, x, dx);

    return (2.0 * effectiveMass / (hbar * hbar)) * (potential[index] - energy);
}

// Revisa que los datos de entrada tengan sentido (lo usan los tres solvers)

static bool validInput(const vector<double>& x, const vector<double>& potential, double hbar){

    return x.size() >= 2 && x.size() == potential.size() && hbar != 0.0;
}

//********************************************/
//*             *Euler solver*               *
//********************************************/

vector<double> solveSchrodingerEuler(
    const vector<double>& x,
    const vector<double>& potential,
    double effectiveMass,
    double energy,
    double hbar,
    double initialPsi,
    double initialDerivative
){

    if (!validInput(x, potential, hbar)){

            return {};
        }

    double dx = x[1] - x[0];

    auto equation = [&](double position, double psi){

        return schrodingerCoefficient(position, x, potential, effectiveMass, energy, hbar, dx) * psi;
    };

    return euler(x.front(), initialPsi, initialDerivative, dx, x.back(), equation);
}


//********************************************/
//*             *Leapfrog solver*            *
//********************************************/

vector<double> solveSchrodingerLeapfrog(
    const vector<double>& x,
    const vector<double>& potential,
    double effectiveMass,
    double energy,
    double hbar,
    double initialPsi,
    double initialDerivative
){

    if (!validInput(x, potential, hbar)){

            return {};
        }

    double dx = x[1] - x[0];

    auto equation = [&](double position, double psi){

        return schrodingerCoefficient(position, x, potential, effectiveMass, energy, hbar, dx) * psi;
    };

    return leapfrog(x.front(), initialPsi, initialDerivative, dx, x.back(), equation);
}

//********************************************/
//*             *Numerov solver*             *
//********************************************/

vector<double> solveSchrodingerNumerov(
    const vector<double>& x,
    const vector<double>& potential,
    double effectiveMass,
    double energy,
    double hbar,
    double initialPsi,
    double initialDerivative
){

    if (!validInput(x, potential, hbar)){

            return {};
        }

    double dx = x[1] - x[0];

    auto equation = [&](double position){

        return schrodingerCoefficient(position, x, potential, effectiveMass, energy, hbar, dx);
    };

    // Numerov necesita dos valores para empezar: psi(x0) y psi(x0 + dx).
    // El segundo se aproxima con una serie de Taylor alrededor de x0.
    // (Si psi(x0) = 0, este valor solo cambia la escala de psi, no la energia.)

    double coefficientAtStart = equation(x.front());

    double firstValue = initialPsi;

    double secondValue = initialPsi + dx * initialDerivative + 0.5 * dx * dx * coefficientAtStart * initialPsi + (dx * dx * dx / 6.0) * coefficientAtStart * initialDerivative;

    return numerov(x.front(), firstValue, secondValue, dx, x.back(), equation);
}
