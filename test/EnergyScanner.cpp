#include <iostream>
#include <vector>
#include <fstream>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>

using namespace std;

// Funcion que ya esta implementada en Schrodinger.cpp
vector<double> solveSchrodingerEuler(
    const vector<double>& x,
    const vector<double>& potential,
    double effectiveMass,
    double energy,
    double hbar,
    double initialPsi,
    double initialDerivative
);

int main() {

    // 1. Configuracion del dominio
    const double initialX = -6.0;
    const double finalX = 6.0;
    const double h = 0.001;

    // 2. Parametros adimensionales
    const double effectiveMass = 1.0;
    const double hbar = 1.0;

    // 3. Condiciones iniciales
    const double initialPsi = 0.0;
    const double initialDerivative = 1.0;

    // 4. Solicitar energia al usuario
    double energy;

    cout << "=====================================\n";
    cout << "       SCHRODINGER ENERGY SCANNER\n";
    cout << "=====================================\n";

    cout << "Introduce una energia E': ";
    cin >> energy;

    if (!cin || !isfinite(energy)) {
        cerr << "Error: introduce una energia valida.\n";
        return 1;
    }

    // 5. Crear los puntos del dominio
    vector<double> x;
    vector<double> potential;

    int numberOfSteps = static_cast<int>(
        round((finalX - initialX) / h)
    );

    for (int i = 0; i <= numberOfSteps; i++) {

        double position = initialX + i * h;

        x.push_back(position);

        // Potencial armonico adimensional
        potential.push_back(0.5 * position * position);
    }

    // 6. Resolver la ecuacion de Schrodinger con Euler
    vector<double> psi = solveSchrodingerEuler(
        x,
        potential,
        effectiveMass,
        energy,
        hbar,
        initialPsi,
        initialDerivative
    );

    if (psi.size() != x.size()) {
        cerr << "Error al calcular la funcion de onda.\n";
        return 1;
    }

    // 7. Mostrar resultados
    cout << fixed << setprecision(12);

    cout << "\nResultados:\n";
    cout << "Energia propuesta: " << energy << '\n';
    cout << "Psi inicial:       " << psi.front() << '\n';
    cout << "Psi final:         " << psi.back() << '\n';

    if (!isfinite(psi.back())) {
        cout << "\nLa solucion produjo un valor no finito.\n";
    }
    else if (psi.back() > 0.0) {
        cout << "\nComportamiento final: POSITIVO\n";
    }
    else if (psi.back() < 0.0) {
        cout << "\nComportamiento final: NEGATIVO\n";
    }
    else {
        cout << "\nLa funcion termina exactamente en cero.\n";
    }

    // 8. Guardar resultados en CSV
    ostringstream filename;

    filename << fixed << setprecision(4)
             << "EnergyScan_E_" << energy << ".csv";

    ofstream outputFile(filename.str());

    if (!outputFile.is_open()) {
        cerr << "No se pudo crear el archivo CSV.\n";
        return 1;
    }

    outputFile << "x,V_x,psi\n";
    outputFile << setprecision(12);

    for (size_t i = 0; i < x.size(); i+= 10) {

        outputFile << x[i] << ","
                   << potential[i] << ","
                   << psi[i] << '\n';
    }

    outputFile.close();

    cout << "\nArchivo generado: " << filename.str() << '\n';

    return 0;
}
