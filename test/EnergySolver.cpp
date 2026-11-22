
#include <iostream>
#include <vector>
#include <cmath>
#include <functional>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

using namespace std;

// Function declaration from Bisection.cpp
double bisection(
    function<double(double)> function,
    double lowerBound,
    double upperBound,
    double tolerance,
    int maxIterations
);

// Function declaration from Schrodinger.cpp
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

    try {

        // 1. Simulation parameters
        double initialX = -3.0;
        double finalX = 3.0;
        double h = 0.001;

        double effectiveMass = 1.0;
        double hbar = 1.0;

        double initialPsi = 0.0;
        double initialDerivative = 1.0;

        // 2. Generate position and potential arrays
        int steps = static_cast<int>(
            round((finalX - initialX) / h)
        );

        vector<double> x(steps + 1);
        vector<double> potential(steps + 1);

        for (int i = 0; i <= steps; i++) {

            double position = initialX + i * h;

            x[i] = position;

            // Harmonic oscillator potential
            potential[i] = 0.5 * position * position;
        }

        // 3. Calculate the wavefunction for a given energy
        auto calculateWavefunction = [&](double energy) {

            vector<double> psi = solveSchrodingerEuler(
                x,
                potential,
                effectiveMass,
                energy,
                hbar,
                initialPsi,
                initialDerivative
            );

            if (psi.empty()) {
                throw runtime_error("Wavefunction calculation failed.");
            }

            return psi.back();
        };

        // 4. Automatic energy scan parameters
        double initialEnergy = 0.1;
        double energyIncrement = 0.1;
        double maximumEnergy = 1.0;

        double previousEnergy = initialEnergy;
        double previousResidual = calculateWavefunction(previousEnergy);

        double lowerEnergy = 0.0;
        double upperEnergy = 0.0;

        bool intervalFound = false;

        // 5. Search for an energy interval with opposite signs
        for (
            double energy = initialEnergy + energyIncrement;
            energy <= maximumEnergy;
            energy += energyIncrement
        ) {

            cout << "Testing energy: " << energy << endl;

            double currentResidual = calculateWavefunction(energy);

            if (!isfinite(currentResidual)) {
                throw runtime_error("Non-finite wavefunction value detected.");
            }

            if (previousResidual * currentResidual < 0.0) {

                lowerEnergy = previousEnergy;
                upperEnergy = energy;

                intervalFound = true;

                break;
            }

            previousEnergy = energy;
            previousResidual = currentResidual;
        }

        if (!intervalFound) {
            throw runtime_error("No energy interval with a sign change was found.");
        }

        cout << "\nEnergy interval found: ["
             << lowerEnergy << ", "
             << upperEnergy << "]" << endl;

        // 6. Apply the bisection method
        double tolerance = 1e-12;
        int maxIterations = 200;

        double calculatedEnergy = bisection(
            calculateWavefunction,
            lowerEnergy,
            upperEnergy,
            tolerance,
            maxIterations
        );

        cout << "\nCalculated energy: "
             << setprecision(12)
             << calculatedEnergy << endl;

        // 7. Calculate the final wavefunction
        vector<double> finalPsi = solveSchrodingerEuler(
            x,
            potential,
            effectiveMass,
            calculatedEnergy,
            hbar,
            initialPsi,
            initialDerivative
        );

        cout << "Final wavefunction value: "
             << finalPsi.back() << endl;

        // 8. Save the calculated wavefunction
        stringstream filename;
        filename << fixed << setprecision(8)
                 << "Wavefunction_E_" << calculatedEnergy << ".csv";

        ofstream outputFile(filename.str());

        if (!outputFile.is_open()) {
            throw runtime_error("Could not create the wavefunction CSV file.");
        }

        outputFile << "x,V_x,psi\n";
        outputFile << setprecision(12);

        for (size_t i = 0; i < x.size(); i+= 10) {

            outputFile << x[i] << ","
                       << potential[i] << ","
                       << finalPsi[i] << "\n";
        }

        outputFile.close();

        cout << "File generated: "
             << filename.str() << endl;

        // 9. Calculate the wavefunction using the theoretical energy
        const double theoreticalEnergy = 0.5;

        vector<double> theoreticalPsi = solveSchrodingerEuler(
            x,
            potential,
            effectiveMass,
            theoreticalEnergy,
            hbar,
            initialPsi,
            initialDerivative
        );

        // 10. Save the theoretical-energy wavefunction
        ofstream theoreticalFile(
            "Wavefunction_Theoretical_E_0.5.csv"
        );

        if (!theoreticalFile.is_open()) {
            throw runtime_error("Could not create the theoretical wavefunction CSV file.");
        }

        theoreticalFile << "x,V_x,psi\n";
        theoreticalFile << setprecision(12);

        for (size_t i = 0; i < x.size(); i+= 10) {

            theoreticalFile << x[i] << ","
                            << potential[i] << ","
                            << theoreticalPsi[i] << "\n";
        }

        theoreticalFile.close();

        cout << "File generated: Wavefunction_Theoretical_E_0.5.csv" << endl;

    }
    catch (const exception& error) {

        cerr << "\nError: " << error.what() << endl;

        return 1;
    }

    return 0;
}
