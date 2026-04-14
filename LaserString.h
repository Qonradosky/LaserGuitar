#ifndef LASERSTRING_H
#define LASERSTRING_H

#include <Arduino.h>
#include <VL53L0X.h>
#include <BLEMIDI_Transport.h>
#include <hardware/BLEMIDI_ESP32.h>

// Odwołanie do globalnego obiektu MIDI z pliku .ino
extern midi::MidiInterface<bleMidi::BLEMIDI_Transport<bleMidi::BLEMIDI_ESP32>, bleMidi::MySettings> MIDI;

class LaserString {
private:
  VL53L0X sensor;

  int stringID;
  int xshutPin;
  int raw;
  int offset;

  int history[5];
  int historyIdx;
  double alpha;
  double filtered_val;

  int actualNote;
  int playingNote;
  bool isPlaying;
  bool isReleasing;
  unsigned long releaseTimer;

  int applyMedianFilter(int nowy_odczyt) {
    history[historyIdx] = nowy_odczyt;
    historyIdx = (historyIdx + 1) % 5;

    int sorted[5];
    for (int i = 0; i < 5; i++) sorted[i] = history[i];

    for (int i = 0; i < 4; i++) {
      for (int j = i + 1; j < 5; j++) {
        if (sorted[i] > sorted[j]) {
          int temp = sorted[i];
          sorted[i] = sorted[j];
          sorted[j] = temp;
        }
      }
    }
    return sorted[2];
  }

  int applyAlphaFilter(int wejscie_z_mediany) {
    filtered_val = (alpha * wejscie_z_mediany) + ((1.0 - alpha) * filtered_val);
    return (int)filtered_val;
  }

public:
  // Konstruktor
  LaserString(int id, int pin) {
    stringID = id;
    xshutPin = pin;
    isPlaying = false;
    isReleasing = false;
    offset = 0;
    actualNote = 0;
    playingNote = -1;
    releaseTimer = 0;

    alpha = 0.15;
    filtered_val = 8000;
    historyIdx = 0;
    for (int i = 0; i < 5; i++) history[i] = 8000;
  }

  // Inicjalizacja
  bool init(int i2c_address) {

    delay(10);

    if (!sensor.init()) {
      return false;
    }
    sensor.setAddress(i2c_address);
    sensor.setTimeout(500);

    //Tryb Long Range
    //sensor.setSignalRateLimit(0.1);
    //sensor.setVcselPulsePeriod(VL53L0X::VcselPeriodPreRange, 18);
    //sensor.setVcselPulsePeriod(VL53L0X::VcselPeriodFinalRange, 14);

    sensor.setMeasurementTimingBudget(50000);

    return true;
  }

  // Kalibracja zera
  void calibrateOffset() {
    long sum = 0;
    int validReadings = 0;

    //zaincjowanie pomiarów
    for (int i = 0; i < 5; i++) {
      sensor.readRangeSingleMillimeters();
      delay(10);
    }

    for (int i = 0; i < 50; i++) {
      int r = sensor.readRangeSingleMillimeters();
      if (r > 0 && r < 8000) {
        sum += r;
        validReadings++;
      }
      delay(10);
    }

    if (validReadings > 0) {
      int averageZero = sum / validReadings;
      offset = averageZero - 100;
    }
  }

  // Główna logika
  void updateAndPlay(int progi[], int liczba_progow, int wielkosc_progu, int midi_nuty[], unsigned long sustain_time) {
    raw = sensor.readRangeSingleMillimeters();
    int skorygowany_odczyt = raw - offset;
    if (skorygowany_odczyt < 0) {
      skorygowany_odczyt = 0;
    }
    if (skorygowany_odczyt >= 0 && skorygowany_odczyt <= 60 && raw < 8000) {
      int nowa_nuta = midi_nuty[actualNote];

      if (!isPlaying) {
        MIDI.sendNoteOn(nowa_nuta, 127, 1);
        playingNote = nowa_nuta;
        isPlaying = true;
        isReleasing = false;
      } else {
        if (playingNote != nowa_nuta) {
          MIDI.sendNoteOff(playingNote, 0, 1);
          MIDI.sendNoteOn(nowa_nuta, 127, 1);
          playingNote = nowa_nuta;
        }
        isReleasing = false;
      }
    } else {

      int mediana = applyMedianFilter(skorygowany_odczyt);
      int aktualny_dystans = applyAlphaFilter(mediana);
      Serial.print(skorygowany_odczyt); // Sygnał surowy (z szumem)
      Serial.print(",");
      Serial.println(aktualny_dystans); // Sygnał po filtracji EMA i Medianie
      
      actualNote = liczba_progow - 1;
      for (int i = 0; i < liczba_progow; i++) {
        int p_dol = progi[i];
        int p_gora = p_dol + wielkosc_progu;

        if (aktualny_dystans >= p_dol && aktualny_dystans < p_gora) {
          actualNote = i;
          break;
        }
      }

      if (isPlaying) {
        if (!isReleasing) {
          releaseTimer = millis();
          isReleasing = true;
        } else {
          if (millis() - releaseTimer >= sustain_time) {
            MIDI.sendNoteOff(playingNote, 0, 1);
            isPlaying = false;
            isReleasing = false;
          }
        }
      }
    }
  }
  int getDistance() {
    return int(filtered_val);
  }
  int getRawDistance() {
    return raw;
  }
  int getOffset() {
    return offset;
  }
};

#endif