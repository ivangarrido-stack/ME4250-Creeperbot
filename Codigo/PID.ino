#include <Wire.h>

// Declaracion de funciones
void detener();
void mover(float salida);
void leerMPU();
float anguloAcel();

// ===== PINES DEL DRIVER =====
const int ENA = 10,  IN1 = 9, IN2 = 8;   // motor izquierdo
const int ENB = 3,  IN3 = 4, IN4 = 5;   // motor derecho

// ===== AJUSTE DE MOTORES =====
float ajusteIzq = 0.7;   // bajar el de la rueda mas rapida
float ajusteDer = 1.0;

// ===== SENSOR =====
const int MPU = 0x68;
int16_t ax, ay, az, gy;
float gy_offset = 0;
float pitch = 0;
float gyroY = 0;
unsigned long lastTime;

// ===== PID =====
float Kp = 18.0;
float Ki = 1;
float Kd = 1;

float Kv = 0.05;           // compensacion de velocidad 
float setpoint = 0;       // se toma solo al calibrar 
float integral = 0;
float velEstimada = 0;    // velocidad estimada a partir de la salida

int velMin = 60;          // PWM minimo para que el motor parta
float anguloCaida = 45;

const unsigned long PERIODO = 5000;   // 5 ms = 200 Hz

void setup() {
  pinMode(ENA, OUTPUT); pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT); pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  detener();

  Wire.begin();
  Wire.setWireTimeout(3000, true);

  // Despertar sensor
  Wire.beginTransmission(MPU);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission();

  delay(2000);

  // Calibrar giroscopio y tomar el angulo de equilibrio
  long suma = 0;
  float sumaAngulo = 0;
  for (int i = 0; i < 500; i++) {
    leerMPU();
    suma += gy;
    sumaAngulo += anguloAcel();
    delay(2);
  }
  gy_offset = suma / 500.0;
  setpoint = sumaAngulo / 500.0;
  pitch = setpoint;

  lastTime = micros();
}

void loop() {
  unsigned long ahora = micros();
  if (ahora - lastTime < PERIODO) return;
  float dt = (ahora - lastTime) / 1000000.0;
  lastTime = ahora;

  leerMPU();

  // 1) Angulo con filtro complementario
  gyroY = (gy - gy_offset) / 131.0;
  pitch = 0.98 * (pitch + gyroY * dt) + 0.02 * anguloAcel();

  // 2) Si se cayo, apagar motores
  if (abs(pitch - setpoint) > anguloCaida) {
    detener();
    integral = 0;
    velEstimada = 0;
    return;
  }

  // 3) Setpoint corregido segun la velocidad (para que frene solo)
  float correccion = constrain(Kv * velEstimada, -5, 5);
  float error = pitch - (setpoint - correccion);

  // 4) PID
  integral += error * dt;
  integral = constrain(integral, -20, 20);
  float salida = Kp * error + Ki * integral + Kd * gyroY;

  // 5) Estimar velocidad (promedio suave de la salida)
  velEstimada = 0.95 * velEstimada + 0.05 * salida;

  // 6) Motores
  mover(salida);
}

// ===== MOTORES =====
// salida positiva = adelante, negativa = atras
void mover(float salida) {
  int vel = constrain(abs(salida), 0, 255);
  if (vel < 5) {
    detener();
    return;
  }

  vel = map(vel, 5, 255, velMin, 255);

  if (salida > 0) {
    digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  } else {
    digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  }
  analogWrite(ENA, constrain(vel * ajusteIzq, 0, 255));
  analogWrite(ENB, constrain(vel * ajusteDer, 0, 255));
}

void detener() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

// ===== SENSOR =====
void leerMPU() {
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU, 12);

  uint8_t b[12];
  for (int i = 0; i < 12; i++) b[i] = Wire.read();

  ax = (b[0] << 8) | b[1];
  ay = (b[2] << 8) | b[3];
  az = (b[4] << 8) | b[5];
  gy = (b[10] << 8) | b[11];
}

float anguloAcel() {
  return atan2(-(float)ax, sqrt((float)ay * ay + (float)az * az)) * 180.0 / PI;
}