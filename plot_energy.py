import pandas as pd
import matplotlib.pyplot as plt
import sys

# Solicitar el archivo CSV
if len(sys.argv) > 1:
    filename = sys.argv[1]
else:
    filename = input("Nombre del archivo CSV: ")

# Leer los resultados
data = pd.read_csv(filename)

# Crear la grafica
plt.figure(figsize=(11, 6))

plt.plot(
    data["x"],
    data["psi"],
    label="Funcion de onda",
    linewidth=1
)

# Escala logaritmica simetrica
plt.yscale("symlog", linthresh=0.01)

plt.xlabel("x'")
plt.ylabel("Psi(x')")
plt.title("Funcion de onda - Metodo de Euler")

plt.axhline(0, color="black", linewidth=0.7)
plt.grid(True, which="both")
plt.legend()

plt.tight_layout()
plt.show()
