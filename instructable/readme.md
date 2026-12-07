# Instructable: LineFollower bouwen

In deze handleiding bouw je de LineFollower met de onderdelen en bestanden uit deze repository. Volg de stappen in volgorde en controleer de bedrading aan de hand van het schema voordat je de batterij aansluit.

## Bestanden die je nodig hebt

- [Bill of materials (BOM)](../bill%20of%20materials/readme.md) — onderdelen en aantallen.
- [Elektrisch schema (PDF)](../technische%20tekeningen/elektronisch/EasyEDA%20Schema%20Finale.pdf) — voedings- en signaalverbindingen.
- [Elektronica-aandachtspunten](../technische%20tekeningen/elektronisch/readme.md) — uitleg over de DRV8833 H-brug en de SLEEP-aansluiting.
- [Mechanische tekening en afbeelding](../technische%20tekeningen/mechanisch/readme.md) — vorm en plaatsing van onderdelen. Het CAD-bestand is [syntheseproject.SLDPRT](../technische%20tekeningen/mechanisch/syntheseproject.SLDPRT) (te openen met geschikte CAD-software).
- [Definitieve code](../code/finaal/) — sketch en bijbehorende bestanden. De sketch is [Syntheseproject_finale_code.ino](../code/finaal/Syntheseproject_finale_code.ino).
- [Sensor-PoC](../code/proof%20of%20concepts/sensor/) en [motor/H-brug-PoC](../code/proof%20of%20concepts/hbridge/) — voorafgaande testopstellingen.

## Onderdelen en gereedschap

Verzamel de onderdelen uit de BOM: Arduino Nano, 8-kanaals IR-lijnsensor, DRV8833 H-brug, twee DC-motoren, twee wielen, batterijhouder met batterijen, prototypeprint en motorbeugels. Gebruik ook draden, soldeerbout, soldeertin en passend bevestigingsmateriaal. Controleer vóór de start of de onderdelen onbeschadigd zijn.

> Werk met de voeding losgekoppeld tijdens solderen en bedraden. Let op de polariteit en controleer op kortsluiting voordat je de batterij aansluit.

## Stap 1 — Test de onderdelen afzonderlijk

Bouw eerst de sensor- en motorproefopstellingen uit de PoC-mappen. Gebruik de schema's en testcode in die mappen.

- Controleer bij de sensor dat alle acht kanalen afzonderlijk reageren wanneer je de sensor boven een lichte en donkere ondergrond beweegt.
- Test bij de H-brug elke motor afzonderlijk en controleer de draairichting.
- Schakel de voeding uit voordat je aansluitingen wijzigt.

Los fouten in de PoC eerst op. Zo voorkom je dat je later moet uitzoeken of een probleem door de sensor, motorsturing of volledige montage komt.

## Stap 2 — Monteer het frame

Gebruik de mechanische tekening als maat- en positieoverzicht. Gebruik de gaten en bevestigingsposities van de tekening; boor of snijd niet op basis van een schatting.

1. Bevestig de twee N20-motorbeugels aan het frame.
2. Plaats de motoren in de beugels en zet ze stevig vast.
3. Druk de wielen op de motorassen. Controleer dat beide wielen vrij kunnen draaien en het frame niet raken.
4. Bevestig de 8-kanaals IR-sensor aan de voorkant, met de sensorelementen naar beneden gericht. Plaats de sensor recht en op gelijke hoogte boven de ondergrond.
5. Bevestig de Arduino Nano, DRV8833 en batterijhouder op de plaatsen die in de tekening passen. Zorg dat je bij de USB-aansluiting kunt en dat de batterij niet kan verschuiven.
6. Leid de bedrading langs het frame en houd die uit de buurt van wielen en motorassen.

Controleer vóór het solderen of de USB-kabel, batterij en alle componenten fysiek bereikbaar blijven.

## Stap 3 — Verbind de Arduino, sensor en motorsturing

Gebruik het [definitieve elektrische schema](../technische%20tekeningen/elektronisch/EasyEDA%20Schema%20Finale.pdf) als leidend schema. De onderstaande pinnen zijn de pinnen die de definitieve sketch gebruikt:

| Onderdeel/signaal | Arduino Nano |
|---|---:|
| Linkermotor, vooruit-signaal naar DRV8833 | D6 |
| Linkermotor, achteruit-signaal naar DRV8833 | D11 |
| Rechtermotor, vooruit-signaal naar DRV8833 | D3 |
| Rechtermotor, achteruit-signaal naar DRV8833 | D5 |
| Sensoruitgang 1 | A7 |
| Sensoruitgang 2 | A6 |
| Sensoruitgang 3 | A5 |
| Sensoruitgang 4 | A4 |
| Sensoruitgang 5 | A3 |
| Sensoruitgang 6 | A2 |
| Sensoruitgang 7 | A1 |
| Sensoruitgang 8 | A0 |

De sensoren worden in de definitieve code in de volgorde A7, A6, A5, A4, A3, A2, A1, A0 uitgelezen. Volg voor de voedingspinnen, de motorkanalen en de exacte aansluiting op de connectoren de labels in het PDF-schema; controleer dat de Arduino, sensor en motordriver een gemeenschappelijke GND hebben.

De DRV8833 moet uit de slaapstand zijn. In de gebruikte print is jumper J2 volgens de elektronica-uitleg dichtgesoldeerd, waardoor SLEEP hoog wordt gehouden. Controleer dit aan de hand van de [uitleg over de H-brug](../technische%20tekeningen/elektronisch/readme.md). Verbind SLEEP niet opnieuw op een andere manier zonder eerst het schema en de printvariant te controleren.

Soldeer de verbindingen op de prototypeprint één voor één. Controleer na elke verbinding dat er geen soldeerbruggen of losse draden zijn. Sluit de batterij nog niet aan.

## Stap 4 — Controleer de bedrading en voeding

Vergelijk elke aansluiting met het schema en met de pinnenlijst hierboven. Controleer in het bijzonder:

- Dat de linker- en rechtermotor niet verwisseld zijn;
- Dat elke motor op de juiste uitgang van de DRV8833 zit;
- Dat de acht sensoruitgangen in de juiste volgorde op A7 tot en met A0 zitten;
- Dat plus en GND niet zijn omgewisseld;
- Dat de batterijspanning en voedingsaansluitingen overeenkomen met het elektrische schema;
- Dat de SLEEP-aansluiting van de DRV8833 correct is ingesteld.

Sluit de batterij pas aan nadat deze controle is afgerond. Til de robot bij de eerste inschakeling van de grond, zodat de wielen vrij kunnen draaien.

## Stap 5 — Upload de definitieve sketch

De sketch is al aanwezig; je hoeft de code niet zelf te schrijven. Gebruik de bestanden uit [code/finaal](../code/finaal/), inclusief `Syntheseproject_finale_code.ino`, `SerialCommand.h`, `SerialCommand.cpp` en `EEPROMAnything.h`.

1. Koppel de batterijvoeding los.
2. Koppel de HC-08-module tijdelijk los van de Arduino, in het bijzonder van de seriële RX/TX-aansluitingen. De HC-08 kan de USB-seriële verbinding tijdens het uploaden verstoren.
3. Open `Syntheseproject_finale_code.ino` in de Arduino IDE. Zorg dat de sketch en de bijbehorende bestanden uit `code/finaal` samen beschikbaar zijn.
4. Sluit de Arduino Nano met een USB-kabel aan op de computer.
5. Kies in **Hulpmiddelen/Tools → Board** het bord **Arduino Nano**.
6. Kies bij **Processor** **ATmega328P**. Als uploaden niet lukt, probeer **ATmega328P (Old Bootloader)**; sommige Nano-klonen gebruiken die bootloader.
7. Kies in **Poort/Port** de seriële poort die bij de Nano hoort.
8. Klik op **Uploaden** en wacht tot de IDE meldt dat het uploaden is voltooid.
9. Koppel USB los, sluit de HC-08 weer aan volgens het elektrische schema en sluit daarna pas de batterij opnieuw aan.

Als uploaden mislukt, controleer dan eerst de geselecteerde poort en processor. Controleer ook dat de HC-08 tijdens het uploaden losgekoppeld is.

## Stap 6 — Test de sensoren en motoren

Zet de robot op een verhoging zodat de wielen vrij kunnen draaien. Schakel de voeding in en controleer of de robot en Arduino normaal opstarten. Houd rekening met het feit dat de definitieve sketch seriële opdrachten verwerkt via de USB-seriële verbinding of de HC-08.

Controleer bij een korte, veilige test dat:

- De sensorarray boven de lijn en de achtergrond verschillende waarden kan waarnemen;
- Beide motoren draaien;
- De rijrichting overeenkomt met links en rechts op de robot;
- De robot stopt wanneer de lijn langere tijd niet wordt waargenomen.

Als een motor de verkeerde kant op draait, schakel de voeding uit en controleer de motoraansluitingen en het schema. Verander niet willekeurig de voedings- of signaaldraden terwijl de robot aanstaat.

## Stap 7 — Kalibreer en stel de rijregeling af

De definitieve sketch bevat de opdrachten `calibrate`, `debug`, `set` en `run`. Verbind met de seriële interface op 9600 baud en gebruik de opdrachten die in de code zijn opgenomen. Kalibreer de sensoren met de sensor boven de donkere lijn en daarna boven de lichte achtergrond, en sla beide metingen op met respectievelijk `calibrate black` en `calibrate white`.

Begin met een lage snelheid en test op een korte, vlakke baan. Pas telkens één instelling tegelijk aan en test opnieuw. Gebruik `debug` om sensorwaarden en rijpositie te controleren. Start de rijtest met `run on` en stop met `run off`. Houd de robot klaar om onmiddellijk uit te schakelen als hij van de baan rijdt.

## Stap 8 — Eindcontrole

Test de volledige robot op de beoogde baan. Controleer rechte stukken en bochten, en let op loskomende draden, een verschuivende batterijhouder, motorwarmte en de hoogte van de sensoren. Herhaal de bedradingcontrole na de test. De robot is klaar wanneer hij de lijn betrouwbaar volgt en de motoren en elektronica stabiel blijven werken.
