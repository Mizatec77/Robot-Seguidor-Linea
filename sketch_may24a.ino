// --- Configuración de Arquitectura de Pines ---
const int ENA = 11; // Pin PWM - Motor A (Izquierdo)
const int IN1 = 10; // Control Dirección Motor A
const int IN2 = 9;  // Control Dirección Motor A

const int ENB = 6;  // Pin PWM - Motor B (Derecho)
const int IN3 = 8;  // Control Dirección Motor B
const int IN4 = 7;  // Control Dirección Motor B

const int leftSensorPin = 2;  // Entrada Digital Sensor Izquierdo
const int rightSensorPin = 3; // Entrada Digital Sensor Derecho

// --- Parámetros de Optimización de Velocidad (PWM) ---
#define BASE_SPEED 90 // Velocidad nominal en línea recta (Crucero)
#define TURN_SPEED 120 // Mayor torque PWM para vencer inercia en curvas

void setup() {
  // Configuración del Bus de Datos de Periféricos
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  
  pinMode(leftSensorPin, INPUT);
  pinMode(rightSensorPin, INPUT);
  
  Serial.begin(9600); // Inicialización del puerto serie para telemetría
}

void loop() {
  // Lectura directa del registro de entrada de periféricos
  int leftSensor = digitalRead(leftSensorPin);
  int rightSensor = digitalRead(rightSensorPin);

  // Máquina de Estados / Lógica Reactiva Inteligente
  if (leftSensor == LOW && rightSensor == LOW) {
    moveForward(); // 0 - 0: Avance Recto
  } 
  else if (leftSensor == LOW && rightSensor == HIGH) {
    turnRight();   // 0 - 1: Desviación detectada, corregir a la derecha
  } 
  else if (leftSensor == HIGH && rightSensor == LOW) {
    turnLeft();    // 1 - 0: Desviación detectada, corregir a la izquierda
  } 
  else {
    stopMotors();  // 1 - 1: Interrupción lógica / Fin de pista / Paro
  }
  
}

// --- Encapsulamiento Modular de Funciones de Movimiento ---
void moveForward() {
  digitalWrite(IN1, HIGH);  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);  digitalWrite(IN4, LOW);
  analogWrite(ENA, BASE_SPEED);
  analogWrite(ENB, BASE_SPEED);
}

void turnRight() {
  digitalWrite(IN1, LOW);   digitalWrite(IN2, HIGH); // Invierte sentido izquierdo
  digitalWrite(IN3, HIGH);  digitalWrite(IN4, LOW);  // Mantiene derecho adelante
  analogWrite(ENA, TURN_SPEED);
  analogWrite(ENB, TURN_SPEED);
}

void turnLeft() {
  digitalWrite(IN1, HIGH);  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);   digitalWrite(IN4, HIGH); // Invierte sentido derecho
  analogWrite(ENA, TURN_SPEED);
  analogWrite(ENB, TURN_SPEED);
}

void stopMotors() {
  digitalWrite(IN1, LOW);   digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);   digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}