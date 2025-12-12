#include <ESP32Servo.h>

#define NUM_ANGULOS 6        // LO QUE ENVIAS POR SERIAL
#define NUM_SERVOS  7        // SERVOS FÍSICOS
#define MAX_POS     20

const int PIN_GIRO    = 5;
const int PIN_CODO1_A = 18;
const int PIN_CODO1_B = 19;
const int PIN_CODO2   = 16;
const int PIN_MUNECA  = 17;
const int PIN_CODO3   = 23;
const int PIN_GARRA   = 4;

Servo servoGiro, servoCodo1A, servoCodo1B, servoCodo2, servoMuneca, servoCodo3, servoGarra;

int posiciones[MAX_POS][NUM_ANGULOS];
int totalPos = 0;

// Posición inicial solicitada
int posActual[NUM_ANGULOS] = {90, 90, 90, 90, 90, 180};

bool esperandoPos = false;

// ------------------------------------------------------------

void aplicarAngulos(int ang[]) {
  servoGiro.write(ang[0]);

  servoCodo1A.write(ang[1]);
  servoCodo1B.write(180 - ang[1]);   // espejo

  servoCodo2.write(ang[2]);
  servoMuneca.write(ang[3]);
  servoCodo3.write(ang[4]);
  servoGarra.write(ang[5]);
}

// Movimiento lineal simultáneo
void moverLineal(int inicio[], int destino[], unsigned long tiempo_ms) {
  const int pasos = 100;
  unsigned long delayPaso = tiempo_ms / pasos;

  float incremento[NUM_ANGULOS];

  for (int i = 0; i < NUM_ANGULOS; i++) {
    incremento[i] = (destino[i] - inicio[i]) / (float)pasos;
  }

  for (int p = 0; p <= pasos; p++) {
    int temp[NUM_ANGULOS];
    for (int i = 0; i < NUM_ANGULOS; i++) {
      temp[i] = inicio[i] + incremento[i] * p;
    }
    aplicarAngulos(temp);
    delay(delayPaso);
  }

  for (int i = 0; i < NUM_ANGULOS; i++) {
    posActual[i] = destino[i];
  }
}

// ------------------------------------------------------------

void setup() {
  Serial.begin(115200);

  servoGiro.attach(PIN_GIRO);
  servoCodo1A.attach(PIN_CODO1_A);
  servoCodo1B.attach(PIN_CODO1_B);
  servoCodo2.attach(PIN_CODO2);
  servoMuneca.attach(PIN_MUNECA);
  servoCodo3.attach(PIN_CODO3);
  servoGarra.attach(PIN_GARRA);

  aplicarAngulos(posActual);

  Serial.println("Sistema iniciado.");
  Serial.println("Angulos iniciales cargados.");
  Serial.println("Comandos: guardarpos | mostrar | moverpos i j tiempo");
}

// ------------------------------------------------------------

void loop() {

  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();

    // ---------------- GUARDAR ----------------
    if (cmd == "guardarpos") {
      if (totalPos >= MAX_POS) {
        Serial.println("Error: memoria llena.");
        return;
      }
      esperandoPos = true;
      Serial.println("Ingrese 6 angulos (0-180) separados por coma:");
    }

    // ---------------- INGRESO DE ANGULOS ----------------
    else if (esperandoPos) {
      int temp[NUM_ANGULOS];
      int idx = 0;

      char buffer[100];
      cmd.toCharArray(buffer, sizeof(buffer));
      char* token = strtok(buffer, ",");

      while (token != NULL && idx < NUM_ANGULOS) {
        int v = atoi(token);
        if (v < 0 || v > 180) {
          Serial.println("Error: angulo fuera de rango.");
          esperandoPos = false;
          return;
        }
        temp[idx++] = v;
        token = strtok(NULL, ",");
      }

      if (idx != NUM_ANGULOS) {
        Serial.println("Error: deben ser 6 valores.");
        esperandoPos = false;
        return;
      }

      for (int i = 0; i < NUM_ANGULOS; i++) {
        posiciones[totalPos][i] = temp[i];
      }

      Serial.print("Posicion ");
      Serial.print(totalPos);
      Serial.println(" guardada. Moviendo brazo...");

      moverLineal(posActual, temp, 2000);
      totalPos++;
      esperandoPos = false;
    }

    // ---------------- MOSTRAR ----------------
    else if (cmd == "mostrar") {
      Serial.println("=== POSICIONES ===");
      for (int i = 0; i < totalPos; i++) {
        Serial.print(i);
        Serial.print(": ");
        for (int j = 0; j < NUM_ANGULOS; j++) {
          Serial.print(posiciones[i][j]);
          if (j < NUM_ANGULOS - 1) Serial.print(", ");
        }
        Serial.println();
      }
    }

    // ---------------- MOVER ----------------
    else if (cmd.startsWith("moverpos")) {
      int i, j;
      unsigned long t;

      if (sscanf(cmd.c_str(), "moverpos %d %d %lu", &i, &j, &t) == 3) {
        if (i < 0 || j < 0 || i >= totalPos || j >= totalPos) {
          Serial.println("Error: indices fuera de rango.");
          return;
        }

        Serial.print("Movimiento ");
        Serial.print(i);
        Serial.print(" -> ");
        Serial.println(j);

        moverLineal(posiciones[i], posiciones[j], t);
        Serial.println("Movimiento completado.");
      } else {
        Serial.println("Formato: moverpos i j tiempo_ms");
      }
    }

    else {
      Serial.println("Comando no reconocido.");
    }
  }
}
