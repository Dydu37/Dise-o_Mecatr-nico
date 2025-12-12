import matplotlib.pyplot as plt

# ================================
# 1) frecuencia absoluta del consumo energético (<50 kWh)
# ================================

Yi_consumo = [3, 9, 15, 21, 27, 33, 39, 45, 51]
fi_consumo = [56, 9, 17, 21, 13, 26, 21, 26, 9]

plt.figure(figsize=(9,6))
plt.plot(Yi_consumo, fi_consumo, marker="o", linewidth=3, color="#0f426f")
plt.title("polígono de frecuencia absoluta\nconsumo energético mensual (<50 kWh)", fontsize=16)
plt.xlabel("marca de clase del consumo energético (kWh)", fontsize=14)
plt.ylabel("número de clientes (fi)", fontsize=14)
plt.xticks(Yi_consumo, fontsize=12)
plt.yticks(fontsize=12)
plt.grid(True, linestyle="--", alpha=1)
plt.tight_layout()
plt.show()



# ==========================================
# 2) frecuencia absoluta del importe total (<50 kWh)
# ==========================================

Yi_importe = [8.5, 15.5, 22.5, 29.5, 36.5, 43.5, 50.5, 57.5, 64.5]
fi_importe = [62, 25, 31, 29, 21, 18, 8, 2, 2]

plt.figure(figsize=(9,6))
plt.plot(Yi_importe, fi_importe, marker="o", linewidth=3, color="#ea854b")
plt.title("polígono de frecuencia absoluta\nimporte total de pago mensual (S/.)", fontsize=16)
plt.xlabel("marca de clase del importe (S/.)", fontsize=14)
plt.ylabel("número de clientes (fi)", fontsize=14)
plt.xticks(Yi_importe, fontsize=12)
plt.yticks(fontsize=12)
plt.grid(True, linestyle="--", alpha=1)
plt.tight_layout()
plt.show()
