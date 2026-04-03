### Sarcina de laborator

#### Partea 1: Achizitie semnal Binar
Pentru un senzor analogic sau digital de temperatura, sa se realizeze o aplicație pentru MCU care va achiziționa periodic semnalul de la senzor selectat din o lista de senzori, va afisa o alerta alerta de un prag prestabilit afisand starile intermediare de conditonare si starea curentă in interfata STDIO fie pe un display LCD, fie interfata seriala. Aplicația va realiza urmatoarele functionalitati
- Achiziție (Sensor Acquisition): citește raw data de la senzor (ADC pentru senzori analogici sau interfață I2C / SPI / UART pentru senzori digitali), la o recurență configurabilă (ex.: 20-100 ms). Expune valoarea brută printr-o interfață internă (de ex. sensor_read()).
- Conditionare semnal binar (Threshold Alerting): implementează detecția depășirii pragurilor configurabile prin aplicarea unei histereze între două valori prestabilite (ex: 25°C ± 1°C), prevenind oscilațiile alertelor la valori aflate în proximitatea pragului. Aplică un filtru de tip treshold si antibouncing pentru validarea persistenței stării, asigurând că alerta se declanșează doar după confirmarea stabilă a depășirii pragului pentru un interval minim configurat.
- Afișare și raportare (Display & Reporting): la o recurență mai mică (ex.: 500 ms) afișează pe LCD prin STDIO (printf) un raport structurat cu valorile procesate intermediare, starea sistemului și eventuale alerte (praguri depășite).

#### Partea 2 - Achizitie Semnal Analogic
Pentru un senzor analogic sau digital de temperatura, sa se realizeze o aplicație pentru MCU care va achiziționa periodic semnalul de la senzor selectat din o lista de senzori, va filtra semnalul si va afisa valorile intermediare si cea curenta prin STDIO fie catre un afisor LCD, fie catre o interfata seriala. Aplicația va realiza urmatoarele functionalitati
- Achiziție (Sensor Acquisition): citește raw data de la senzor (ADC pentru senzori analogici sau interfață I2C / SPI / UART pentru senzori digitali), la o recurență configurabilă (ex.: 20-100 ms). Expune valoarea brută printr-o interfață internă (de ex. sensor_read()).
- Condiționare semnal (Signal Conditioning): primește valorile raw, aplică operații de preprocesare: saturare, filtrare „sare și piper” (median filter), mediere ponderată. Rularea acestui task poate rula la aceeași recurență sau la o recurență derivată.
- Afișare și raportare (Display & Reporting): la o recurență mai mică (ex.: 500 ms) afișează pe LCD prin STDIO (printf) un raport structurat cu valorile procesate, starea sistemului și eventuale alerte (praguri depășite).

Cerințe suplimentare: Pentru lucrările de laborator cu senzori, respectați următoarele
recomandări pentru structură, modularitate și validare:
- Structurați aplicația modular, separând logica de achiziție, condiționare și alertare în module software dedicate.
- Utilizați diagrame de flux și/sau diagrame de stare pentru a descrie procesarea semnalului și scenariile de alertă.
- Implementați debouncing software pentru semnalele binare (butoane, senzori digi-
tali).
- Dacă folosiți FreeRTOS - creați taskuri dedicate pentru fiecare funcționalitate majoră
(achiziție, condiționare, alertă, afișare).
- Pentru comunicarea între taskuri, utilizați semafoare binare sau mutex pentru protecția variabilelor globale.
- Afișați valorile intermediare, starea sistemului și alertele catre STDIO prin LCD sau interfață serială.
- Reutilizați modulele pentru senzori, LED-uri și interfață de afișare, evitând duplicarea codului.
- Testați fiecare scenariu de alertă și filtrare conform criteriilor de validare definite.
- Documentați clar arhitectura, diagramele de flux/stare, interfețele HW/SW și scenariile de testare.
- Consultați resursele teoretice despre achiziție, condiționare și proiectare modulară.
- Sistemul trebuie să răspundă la schimbarea semnalului cu o latență sub 100ms.
- utilizati instrumente de analiză și vizualizare a datelor (ex.: Arduino Serial Plotter) pentru a monitoriza performanța sistemului în timp real.

- Varianta C (100% din punctajul maxim): Implementarea sistem de monitorizare a doi senzori, unul analogic si unul digital cu afisarea valorilor si alertelor de la ambii senzori pe display LCD.
