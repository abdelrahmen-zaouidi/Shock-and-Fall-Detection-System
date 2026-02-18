/* * Projet : Détection Chute/Choc Ascenseur
 * Proteus VSM Studio Version
 */

// 1. DÉFINITIONS GLOBALES (Doivent être ici pour être visibles par setup et loop)
const int PIN_X = A0;
const int PIN_Y = A1;
const int PIN_Z = A2;
const int PIN_LED = 8;
const int PIN_BUZZER = 9;

const float V_REF = 5.0;      
const float ZERO_G = 1.65;    
const float SENSITIVITY = 0.330; 
const float THRESHOLD_FALL = 0.5; 
const float THRESHOLD_SHOCK = 3.0; 

//---CONFIG_BEGIN---
#pragma GCC push_options
#pragma GCC optimize ("Os")

#include <core.h> 
#include <cpu.h>
#include <TimerOne.h>

#pragma GCC pop_options

CPU &cpu = Cpu;
TimerOne &timer1 = Timer1;

void peripheral_setup () {
  // Config des pins
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
}

void peripheral_loop() {
}
//---CONFIG_END---

void setup () {
  peripheral_setup();
  Serial.begin(9600);
  
  // Test visuel au démarrage
  digitalWrite(PIN_LED, HIGH);
  delay(500);
  digitalWrite(PIN_LED, LOW);
  
  Serial.println("System Initialized...");
}

void loop() {
  peripheral_loop();

  // Lecture analogique
  int rawX = analogRead(PIN_X);
  int rawY = analogRead(PIN_Y);
  int rawZ = analogRead(PIN_Z);

  // Conversion en G
  float vX = (rawX * V_REF) / 1023.0;
  float vY = (rawY * V_REF) / 1023.0;
  float vZ = (rawZ * V_REF) / 1023.0;

  float gX = (vX - ZERO_G) / SENSITIVITY;
  float gY = (vY - ZERO_G) / SENSITIVITY;
  float gZ = (vZ - ZERO_G) / SENSITIVITY;

  // Magnitude résultante
  float totalG = sqrt(gX*gX + gY*gY + gZ*gZ);

  // Logique de détection
  if (totalG < THRESHOLD_FALL) {
    digitalWrite(PIN_LED, HIGH);
    tone(PIN_BUZZER, 2000); 
    Serial.print("FALL DETECTED: "); Serial.println(totalG);
  } 
  else if (totalG > THRESHOLD_SHOCK) {
    digitalWrite(PIN_LED, HIGH);
    tone(PIN_BUZZER, 500);
    Serial.print("SHOCK DETECTED: "); Serial.println(totalG);
  } 
  else {
    digitalWrite(PIN_LED, LOW);
    noTone(PIN_BUZZER);
  }

  delay(100); 
}