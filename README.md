## O projekcie
<img width="888" height="168" alt="image" src="https://github.com/user-attachments/assets/8dfaf703-4aaf-4d86-a44a-4649afe37362" />

**LaserGuitar** to prototyp bezdotykowego instrumentu muzycznego, zrealizowany w ramach pracy inżynierskiej. Tradycyjne struny zostały zastąpione wiązkami światła podczerwonego, emitowanymi przez kaskadę czujników Time-of-Flight (ToF). Urządzenie analizuje ułożenie dłoni muzyka w czasie rzeczywistym i przesyła komunikaty dźwiękowe do zewnętrznych syntezatorów.

Największym wyzwaniem inżynierskim rozwiązanym w tym projekcie było ustabilizowanie zaszumionych odczytów z czujników optycznych przy zachowaniu minimalnych opóźnień (<21 ms).

## Główne funkcjonalności i osiągnięcia
* **Cyfrowe Przetwarzanie Sygnałów (DSP):** Autorska implementacja kaskady filtrów (medianowego i wykładniczego pierwszego rzędu) w `C++`, gwarantująca płynną zmianę nut i ignorowanie szarpania "strun".
* **Bezprzewodowa komunikacja (IoT):** Niskolatencyjna transmisja danych przy użyciu protokołu **Bluetooth Low Energy (BLE) MIDI**.
* **Integracja Hardware:** Obsługa kaskady czujników **VL53L0X** na wspólnej magistrali **I2C** z wykorzystaniem sprzętowych linii wybudzających (XSHUT) do dynamicznej adresacji.
* **Rapid Prototyping:** Zaprojektowanie i druk 3D dedykowanego gryfu oraz holderów optymalizujących kąt widzenia (FOV) sensorów.

## 🛠️ Stack technologiczny
`C++` | `ESP32` | `I2C` | `BLE MIDI` | `VL53L0X (ToF)`
