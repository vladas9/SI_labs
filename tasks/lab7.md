# 5.2 Sarcina de Laborator

## 5.2.1 Partea 1 — Control Actuator Binar

Pentru un **actuator binar** (bec de iluminare prin releu sau altul convenit cu mentorul), se va realiza o aplicație pentru MCU care va interpreta comenzi de control de la utilizator prin STDIO (serial sau keypad), va controla actuatorul și va afișa starea curentă pe un display LCD.

---

## Funcționalități

### 1. Control Actuator Binar *(Actuator Control)*
- Primește comenzi **ON/OFF** de la utilizator prin STDIO (serial/tastatură)
- Aplică **debouncing** și controlează starea actuatorului (releu, LED) la o recurență configurabilă (ex.: 50–100 ms)
- Expune starea actuatorului printr-o interfață internă (ex. `actuator_get_state()`)

### 2. Condiționare Semnal *(Signal Conditioning)*
- Aplică operații de preprocesare: **saturare**, **debouncing software** pentru eliminarea comutărilor false, **validare persistentă** a stării
- Poate rula la aceeași recurență sau derivată

### 3. Afișare și Raportare *(Display & Reporting)*
- La o recurență mai mică (ex.: 500 ms), afișează pe LCD sau STDIO (`printf`) un raport structurat cu starea actuatorului și eventuale alerte

---

## Materiale și Resurse Necesare

### Hardware
| Componentă | Detalii |
|---|---|
| Microcontroler | Compatible FreeRTOS (ex.: Arduino Mega, ESP32) |
| LED-uri | Verde, roșu sau galben, cu rezistență de limitare |
| Actuator | Releu cu optocuplor|
| Display | LCD pentru afișarea datelor |
| Altele | Breadboard, cabluri jumper, sursă USB sau baterie |
 
### Software
- **PlatformIO** — mediu de dezvoltare
- **Wokwi** sau **Proteus** — simulare și testare
- **Monitor Serial** (PlatformIO), **TeraTerm** sau **PuTTY** — emulator terminal serial
- **draw.io** sau **Lucidchart** — realizarea diagramelor

---