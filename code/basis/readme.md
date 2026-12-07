# Basisprogramma line follower

Deze map bevat het basisprogramma, de benodigde hulplibraries en de Arduino-sketch. De sketch leest acht analoge sensoren, berekent de lijnpositie en ondersteunt seriële instellingen, kalibratie en EEPROM-opslag.

## Hardware

- Arduino Nano/Uno met sensoren aangesloten op A0 t/m A7.
- Start/stop-knop aangesloten op D12 en GND/VCC volgens het schema: de ingang moet LOW zijn wanneer de knop niet is ingedrukt en HIGH wanneer hij is ingedrukt. Gebruik hiervoor de externe pull-downweerstand uit het schema.
- Status-led op D13.
- HC-08 aangesloten op de hardware-seriële poort (RX/TX); gebruik 9600 baud. Houd er rekening mee dat Bluetooth en de USB-seriële monitor dezelfde seriële poort delen.

## Starten en stoppen

Het programma start gestopt. Druk op de knop op D12 om te starten; druk nogmaals om te stoppen. De ingang wordt softwarematig 50 ms ontdenderd. De seriële opdrachten `start` en `stop` doen hetzelfde. De seriële parser blijft opdrachten verwerken wanneer het programma gestopt is.

## Seriële opdrachten

Stuur opdrachten met een spatie tussen opdracht en argument en sluit elke opdracht af met een carriage return (CR):

- `start` — start de verwerking.
- `stop` — stopt de verwerking.
- `set cycle <microseconden>` — stelt de cyclustijd in en slaat die op in EEPROM.
- `calibrate black` — slaat de huidige sensorwaarden op als zwartkalibratie.
- `calibrate white` — slaat de huidige sensorwaarden op als witkalibratie.
- `debug on` — toont bij elke meetcyclus de genormaliseerde sensorwaarden en berekende positie, plus instellingen en timing.
- `debug off` — schakelt de periodieke sensoruitvoer uit.
- `debug` — toont de debugstatus en, als debug aan staat, de instellingen.

Sensorwaarden worden alleen periodiek naar de seriële verbinding gestuurd wanneer `debug on` actief is. Kalibratiegegevens en de cyclustijd worden in EEPROM bewaard.

## Bestanden

- `syntheseproject_basis_Code.ino` — de basis-sketch.
- `SerialCommand.h` en `SerialCommand.cpp` — seriële commandoparser.
- `EEPROMAnything.h` — EEPROM-hulpfuncties.
