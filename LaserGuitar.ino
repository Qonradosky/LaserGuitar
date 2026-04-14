#include <Wire.h>
#include "LaserString.h"

// TWORZENIE INSTANCJI BLUETOOTH MIDI
BLEMIDI_CREATE_INSTANCE("LaserGuitar", MIDI);

// ==========================================
// KONFIGURACJA SPRZĘTU

// ==========================================
const int liczba_strun = 3;
const int START_ADDRESS = 0x30;

// ZMIENNE MUZYCZNE I PROGI
int pierwszy_prog = 83;
int midi_nuty[] = {77,76,75,74,73,72,71,70,69,68,67,66,65,64,63,62,61}; 
const int liczba_progow = 17;
const int wielkosc_progu = 20;
int progi[liczba_progow] = {};
const unsigned long sustain_time =1500; // 1.5 sekundy wybrzmiewania
unsigned long lastPrintTime = 0;
// ==========================================
// TWORZENIE OBIEKTÓW STRUN (id, pin_XSHUT)
// ==========================================
LaserString struna0(0, 5);
LaserString struna1(1, 18);
LaserString struna2(2, 19);

void setup() {
  Serial.begin(115200); 
  Wire.begin();

  //Usypianie czujników
  pinMode(5,OUTPUT); digitalWrite(5,LOW);
  pinMode(18,OUTPUT); digitalWrite(18,LOW);
  pinMode(19,OUTPUT); digitalWrite(19,LOW);
  delay(10);

  // Inicjalizacja tablicy progów
  progi[0] = pierwszy_prog;
  for(int i = 1; i < liczba_progow; i++) {
    progi[i] = progi[i-1] + wielkosc_progu;
  }

  Serial.println("Budzenie czujnikow i kalibracja zera...");

  //Budzenie S0
  digitalWrite(5,HIGH);
  delay(10);
  if (struna0.init(START_ADDRESS)) {
    struna0.calibrateOffset();
    Serial.println("Struna 0 gotowa i skalibrowana.");
  }
  
  //Budzenie S1
  digitalWrite(18,HIGH);
  delay(10);
  if (struna1.init(START_ADDRESS + 1)) {
    struna1.calibrateOffset();
    Serial.println("Struna 1 gotowa i skalibrowana.");
  }                                                                                    

  //Budzenie S2
  digitalWrite(19,HIGH);
  delay(10);
  if (struna2.init(START_ADDRESS + 2)) {
    struna2.calibrateOffset();
    Serial.println("Struna 2 gotowa i skalibrowana.");
  }
  
  delay(1000); 
  MIDI.begin(); 
  Serial.println("Bluetooth MIDI gotowy!");
}

void loop() {
  //struna0.updateAndPlay(progi, liczba_progow, wielkosc_progu, midi_nuty, sustain_time);
  struna1.updateAndPlay(progi, liczba_progow, wielkosc_progu, midi_nuty, sustain_time);
  //struna2.updateAndPlay(progi, liczba_progow, wielkosc_progu, midi_nuty, sustain_time);

  /*if (millis() - lastPrintTime > 100) {
    Serial.print("S0: "); Serial.print(struna0.getDistance()); Serial.print(" mm\t");Serial.print(struna0.getRawDistance()); Serial.print(" mm\t|\t" );
    Serial.print("S1: "); Serial.print(struna1.getDistance()); Serial.print(" mm\t");Serial.print(struna1.getRawDistance()); Serial.print(" mm\t|\t");
    Serial.print("S2: "); Serial.print(struna2.getDistance()); Serial.print(" mm\t");Serial.print(struna2.getRawDistance());  Serial.println(" mm");
    
    lastPrintTime = millis();
  }*/

  delay(20); 
}