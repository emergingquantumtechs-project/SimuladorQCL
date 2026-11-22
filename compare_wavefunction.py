import sys
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt

# Leer el archivo CSV indicado al ejecutar el programa
filename = sys.argv[1]

data = pd.read_csv(filename)

x = data["x"].to_numpy()
psi = data["psi"].to_numpy()

# 1. Calcular la integral de la funcion de onda al cuadrado
integral = np.trapezoid(psi**2, x)

# 2. Calcular el factor de normalizacion
normalizationFactor = np.sqrt(integral)

# 3. Normalizar la funcion de onda numerica
psiNormalized = psi / normalizationFactor

# 4. Calcular la solucion analitica del estado fundamental
psiAnalytical = (1 / np.pi**0.25) * np.exp(-x**2 / 2)

# 5. Graficar ambas soluciones
plt.figure(figsize=(10, 6))

plt.plot(
    x,
    psiNormalized,
    label="Euler (normalizada)"
)

plt.plot(
    x,
    psiAnalytical,
    "--",
    label="Solucion analitica"
)

plt.xlabel("x'")
plt.ylabel("Psi normalizada")
plt.title("Comparacion de funciones de onda - Estado fundamental")

plt.grid(True)
plt.legend()
plt.tight_layout()

plt.show()

print("Factor de normalizacion:", normalizationFactor)
print("Valor numerico en x = 6:", psiNormalized[-1])
print("Valor analitico en x = 6:", psiAnalytical[-1])
