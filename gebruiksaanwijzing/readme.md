# Gebruiksaanwijzing LineFollower

## Batterijen

- Controleer vóór gebruik of de batterijen voldoende zijn opgeladen.
- Schakel de robot uit voordat u de batterijen vervangt.
- Gebruik alleen batterijen van het juiste type en let op de polariteit.
- Gebruik geen beschadigde, opgezwollen of lekkende batterijen.
- Laad batterijen op met een geschikte oplader volgens de instructies van de fabrikant. Laat ze tijdens het laden niet onbeheerd achter.

## Bluetooth-verbinding

De robot gebruikt een HC-08 Bluetooth BLE-module en seriële communicatie op **9600 baud**. Gebruik op een smartphone de **Serial Bluetooth Terminal**-app. Koppel/verbind met de HC-08 en stuur opdrachten via de terminal; verstuur elke opdracht als een aparte regel.

De HC-08 is aangesloten op de Arduino Nano via UART (TXD van de module naar RX/D0, RXD naar TX/D1 en GND naar GND). De module gebruikt 3,3 V-logicaniveaus. Controleer het type moduleprint en de aansluitingen; bescherm de RXD-ingang tegen een 5 V-signaal met een geschikte niveauomzetter of spanningsdeler. Koppel de module tijdens het uploaden van de Arduino los van D0/D1 en sluit hem daarna weer aan.

## Commando's

De opdrachten hieronder komen overeen met de finale `.ino`-code. Er zijn geen `start`- of `stop`-commando's en de code gebruikt geen fysieke start/stop-knop.

| Commando | Werking |
|---|---|
| `run on` | Schakelt de motorbesturing in. |
| `run off` | Schakelt de motorbesturing uit. |
| `debug` | Print de huidige instellingen, sensormetingen, positie en rekentijd. Dit commando heeft geen `on`/`off`-optie en zet geen continue debugmodus aan. |
| `set cycle <µs>` | Stelt de regelcyclus in microseconden in. |
| `set power <waarde>` | Stelt het basismotorvermogen in. |
| `set diff <waarde>` | Stelt de motorverdeling in. |
| `set kp <waarde>` | Stelt de proportionele versterking in. |
| `set kd <waarde>` | Stelt de afgeleide versterking in. |
| `set ki <waarde>` | Slaat de waarde op, maar de finale code gebruikt `ki` niet in de berekening. |
| `set hold <ms>` | Stelt in hoeveel milliseconden de lijn verloren mag zijn voordat `run` wordt uitgezet. |
| `calibrate black` | Leest en bewaart de sensormetingen boven de zwarte lijn. |
| `calibrate white` | Leest en bewaart de sensormetingen boven de lichte ondergrond. |

`set`-instellingen en kalibratiewaarden worden in EEPROM opgeslagen. De code controleert de ingevoerde waarden niet op bereik. Gebruik dus geldige waarden voor de robot en pas instellingen voorzichtig aan.

### Voorbeeldbediening

1. Zet de robot op de baan en maak verbinding met de HC-08 via Serial Bluetooth Terminal.
2. Kalibreer boven de zwarte lijn en daarna boven de lichte ondergrond:

   ```text
   calibrate black
   calibrate white
   ```

3. Vraag de actuele instellingen en sensordata op met `debug`.
4. Start en stop de motorbesturing met:

   ```text
   run on
   run off
   ```

5. Gebruik `run off` voordat u de robot oppakt of instellingen aanpast. Houd de robot bij de eerste test vrij van obstakels en zorg dat u de voeding snel kunt uitschakelen.

## Instellingen en drie rondes

De exacte instellingen waarmee drie rondes zijn gereden, staan niet in de finale code of de beschikbare projectdocumentatie. De code leest ze bij het opstarten uit EEPROM; er zijn geen ingebouwde standaardwaarden waarmee de gebruikte waarden betrouwbaar zijn af te leiden. Daarom worden hier geen waarden verzonnen.

Vul na controle van de gebruikte robot/EEPROM of de oorspronkelijke testnotities de werkelijk gereden waarden in:

| Instelling | Waarde gebruikt voor drie rondes |
|---|---|
| `cycle` (µs) | Nog te bevestigen |
| `power` | Nog te bevestigen |
| `diff` | Nog te bevestigen |
| `kp` | Nog te bevestigen |
| `kd` | Nog te bevestigen |
| `ki` | Niet gebruikt door de finale regelberekening |
| `hold` (ms) | Nog te bevestigen |

Noteer ook de kalibratiewaarden/omstandigheden en of de batterij volledig was opgeladen, zodat de proef reproduceerbaar is. De actuele parameters kunnen met `debug` worden uitgelezen; dat bevestigt alleen de huidige EEPROM-instellingen, niet op zichzelf dat dit de waarden van de drie rondes zijn.

## Kalibratie

Kalibreer op de baan en onder de lichtomstandigheden waarin de robot zal rijden:

1. Houd de sensoren boven de zwarte lijn en stuur `calibrate black`.
2. Houd de sensoren boven de lichte ondergrond en stuur `calibrate white`.
3. Stuur `debug` en controleer de waarden. Kalibreer opnieuw als de metingen niet overeenkomen met de ondergrond of sterk wisselen.

## Problemen oplossen

| Probleem | Controle / oplossing |
|---|---|
| Geen Bluetooth-verbinding | Controleer voeding, HC-08, Bluetooth-koppeling en dat de terminal op 9600 baud werkt. Controleer ook de TX/RX-kruisverbinding en gemeenschappelijke GND. |
| Commando wordt niet herkend | Stuur de exacte spelling uit de tabel, bijvoorbeeld `run on` (niet `start`), met een regeleinde. |
| Robot beweegt niet | Controleer batterijen en motorbedrading en stuur `run on`. Controleer daarna sensorkalibratie met `debug`. |
| Robot volgt de lijn niet goed | Kalibreer opnieuw met `calibrate black` en `calibrate white`; controleer de sensorwaarden en pas de bevestigde rij-instellingen voorzichtig aan. |
| Robot stopt na lijnverlies | De code zet `run` uit nadat de lijn langer dan `hold` milliseconden verloren is. Controleer de sensoren en `set hold`. |
| Upload mislukt | Koppel de HC-08 tijdelijk los van Arduino D0/RX en D1/TX en probeer opnieuw. |
