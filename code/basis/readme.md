# Basisprogramma line follower

Deze map bevat het basisprogramma, de benodigde hulplibraries en de Arduino-sketch. De sketch leest acht analoge sensoren, berekent de lijnpositie en ondersteunt seriële instellingen, kalibratie en EEPROM-opslag.

## Hardware

- Arduino Nano/Uno met sensoren aangesloten op A0 t/m A7.
- Start/stop-knop op D12 met een externe pull-downweerstand: LOW wanneer niet ingedrukt, HIGH wanneer ingedrukt.
- Status-led op D13.
- HC-08 aangesloten op hardware RX/TX op 9600 baud. Bluetooth en USB-serieel delen dezelfde poort.

## Starten en stoppen

Het programma start gestopt. Een druk op D12 wisselt tussen start en stop. D12 is ingesteld als `INPUT`; de pin-change interrupt voor PCINT4 zet alleen een vlag. De loop leest de knop en voert softwarematige ontdendering van 50 ms uit. Seriële opdrachten `start` en `stop` kunnen ook worden gebruikt; de seriële parser blijft werken wanneer het programma gestopt is.

## Seriële opdrachten

Sluit elke opdracht af met een carriage return (CR):

- `start` — start de verwerking.
- `stop` — stopt de verwerking.
- `set cycle <microseconden>` — stelt de cyclustijd in en slaat deze op in EEPROM.
- `calibrate black` — slaat de huidige sensorwaarden op als zwartkalibratie.
- `calibrate white` — slaat de huidige sensorwaarden op als witkalibratie.
- `debug on` — toont bij elke meetcyclus de genormaliseerde sensorwaarden en berekende positie.
- `debug off` — schakelt de periodieke sensoruitvoer uit.
- `debug` — toont de debugstatus en, wanneer debug aan staat, instellingen en timing.

Sensorwaarden worden alleen periodiek naar de seriële verbinding gestuurd wanneer `debug on` actief is. Kalibratiegegevens en de cyclustijd worden in EEPROM bewaard.

## Bestanden

- `syntheseproject_basis_Code.ino` — de basis-sketch.
- `SerialCommand.h` en `SerialCommand.cpp` — seriële commandoparser.
- `EEPROMAnything.h` — EEPROM-hulpfuncties.
