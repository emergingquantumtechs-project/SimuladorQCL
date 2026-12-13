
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

//********************************************/
//*           Simulation parameters          *
//********************************************/

const double initialX = -3.0;
const double finalX = 3.0;
const double h = 0.001;

const double effectiveMass = 1.0;
const double hbar = 1.0;

const double initialPsi = 0.0;
const double initialDerivative = 1.0;

//********************************************/
//*          Positions and potential         *
//********************************************/

// Harmonic oscillator potential
double harmonicPotential(double position){

    return 0.5 * position * position;
}

void buildGrid(vector<double>& x, vector<double>& potential){

    int steps = static_cast<int>(round((finalX - initialX) / h));

    for (int i = 0; i <= steps; i++){

        double position = initialX + i * h;

        x.push_back(position);
        potential.push_back(harmonicPotential(position));
    }
}

//********************************************/
//*         Value of psi at the boundary     *
//********************************************/

// For an allowed energy, psi at the right boundary must be zero.
// This value is the function that the bisection method uses.

double psiAtBoundary(double energy, const vector<double>& x, const vector<double>& potential){

    vector<double> psi = solveSchrodingerEuler(x, potential, effectiveMass, energy, hbar, initialPsi, initialDerivative);

    if (psi.empty()){

        throw runtime_error("Wavefunction calculation failed.");
    }

    return psi.back();
}

//********************************************/
//*         Search for a sign change         *
//********************************************/

// Tries energies E, E + step, E + 2*step, ... and stops at the first
// pair where psi at the boundary changes sign. The root is between them.

void findEnergyInterval(
    function<double(double)> residual,
    double initialEnergy,
    double energyStep,
    double maximumEnergy,
    double& lowerEnergy,
    double& upperEnergy
){

    double previousEnergy = initialEnergy;
    double previousValue = residual(previousEnergy);

    int numberOfTests = static_cast<int>(round((maximumEnergy - initialEnergy) / energyStep));

    for (int i = 1; i <= numberOfTests; i++){

        double energy = initialEnergy + i * energyStep;
        double value = residual(energy);

        cout << "Testing energy: " << energy << endl;

        if (previousValue * value < 0.0){

            lowerEnergy = previousEnergy;
            upperEnergy = energy;

            return;
        }

        previousEnergy = energy;
        previousValue = value;
    }

    throw runtime_error("No energy interval with a sign change was found.");
}

//********************************************/
//*           Save the wavefunction          *
//********************************************/

void saveWavefunction(double energy, const vector<double>& x, const vector<double>& potential, const vector<double>& psi){

    stringstream filename;
    filename << fixed << setprecision(8) << "Wavefunction_E_" << energy << ".csv";

    ofstream outputFile(filename.str());

    if (!outputFile.is_open()){

        throw runtime_error("Could not create the wavefunction CSV file.");
    }

    outputFile << "x,V_x,psi\n";
    outputFile << setprecision(12);

    // Only one of every 10 points is saved to keep the file small
    for (size_t i = 0; i < x.size(); i += 10){

        outputFile << x[i] << "," << potential[i] << "," << psi[i] << "\n";
    }
}

//********************************************/
//*                  Main                    *
//********************************************/

int main(){

    try {

        // Positions and potential
        vector<double> x;
        vector<double> potential;

        buildGrid(x, potential);

        // Function for the root search: psi at the boundary for a given energy
        auto residual = [&](double energy){

            return psiAtBoundary(energy, x, potential);
        };

        // Find an interval that contains the energy, then apply bisection
        double lowerEnergy = 0.0;
        double upperEnergy = 0.0;

        findEnergyInterval(residual, 0.1, 0.1, 1.0, lowerEnergy, upperEnergy);

        cout << "\nEnergy interval found: [" << lowerEnergy << ", " << upperEnergy << "]" << endl;

        double energy = bisection(residual, lowerEnergy, upperEnergy, 1e-12, 200);

        cout << "\nCalculated energy: " << setprecision(12) << energy << endl;

        // Final wavefunction and CSV file
        vector<double> psi = solveSchrodingerEuler(x, potential, effectiveMass, energy, hbar, initialPsi, initialDerivative);

        cout << "Final wavefunction value: " << psi.back() << endl;

        saveWavefunction(energy, x, potential, psi);

    }
    catch (const exception& error){

        cerr << "\nError: " << error.what() << endl;

        return 1;
    }

    return 0;
}
