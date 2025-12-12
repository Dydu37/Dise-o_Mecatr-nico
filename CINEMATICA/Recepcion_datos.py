import numpy as np
import matplotlib.pyplot as plt

# Configuración fija
posicion_inicial = np.array([90, 90, 90, 90, 90, 180])
T = 5.0      # segundos por movimiento
N = 100      # puntos por movimiento

# Memoria de trayectoria
datos = [posicion_inicial]
tiempo_global = []
trayectoria_global = [[] for _ in range(6)]
tiempo_actual = 0.0

print("Sistema inicializado.")
print("Posición inicial:", posicion_inicial.tolist())
print("Comandos:")
print("- 6 ángulos separados por comas")
print("- grafica → mostrar trayectoria")
print("- salir   → terminar\n")

while True:
    entrada = input("> ").strip().lower()

    # Comandos
    if entrada == "salir":
        break

    if entrada == "grafica":
        if not tiempo_global:
            print("No hay datos almacenados para graficar.")
            continue

        plt.figure(figsize=(9, 5))
        for i in range(6):
            plt.plot(tiempo_global, trayectoria_global[i], label=f"Articulación {i+1}")

        plt.xlabel("Tiempo (s)")
        plt.ylabel("Ángulo (°)")
        plt.title("Trayectoria del brazo robótico")
        plt.legend()
        plt.grid(True)
        plt.show()
        continue

    # Entrada de ángulos
    try:
        nuevo = np.array([float(x) for x in entrada.split(",")])

        if len(nuevo) != 6:
            print("Error: deben ser 6 ángulos.")
            continue

        if not np.all((0 <= nuevo) & (nuevo <= 180)):
            print("Error: ángulos fuera de rango (0–180).")
            continue

        anterior = datos[-1]
        t_local = np.linspace(0, T, N)

        for k in range(N):
            t = tiempo_actual + t_local[k]
            tiempo_global.append(t)

            interp = anterior + (nuevo - anterior) * (t_local[k] / T)
            for j in range(6):
                trayectoria_global[j].append(interp[j])

        tiempo_actual += T
        datos.append(nuevo)

        print("Movimiento guardado.")

    except ValueError:
        print("Entrada inválida.")

print("\nPosiciones registradas:")
for i, d in enumerate(datos):
    print(f"{i}: {d.tolist()}")
