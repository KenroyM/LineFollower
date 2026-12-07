# Gebruiksaanwijzing LineFollower

## Batterijen

- Controleer voordat u de robot gebruikt of de batterijen voldoende zijn opgeladen.
- Schakel de robot uit voordat u de batterijen vervangt.
- Gebruik alleen batterijen van het juiste type en sluit deze aan volgens de polariteit op de robot.
- Plaats de batterijen met de juiste polariteit en zet het batterijklepje goed vast.
- Gebruik geen beschadigde, opgezwollen of lekkende batterijen.
- Laad de batterijen op met een geschikte oplader en volgens de instructies van de fabrikant.
- Laat batterijen tijdens het laden niet onbeheerd achter.

## Verbinding maken met laptop of smartphone

1. Schakel de robot in.
2. Open de draadloze communicatie-applicatie of het communicatieprogramma op de laptop of smartphone.
3. Zoek naar het draadloze netwerk of Bluetooth-apparaat van de LineFollower.
4. Maak verbinding met de robot.
5. Open daarna een seriële of andere opdrachteninterface als dat nodig is.

## Commando's

Voer de volgende commando's via de draadloze verbinding uit:

| Commando | Beschrijving |
|---|---|
| `debug [on/off]` | Schakelt uitgebreide debug-informatie in of uit |
| `start` | Start de robot |
| `stop` | Stopt de robot |
| `set cycle [µs]` | Stelt de cyclusduur in microseconden in |
| `set power [0..255]` | Stelt het maximale motorvermogen in |
| `set diff [0..1]` | Stelt het verschil of de verdeling tussen de motoren in |
| `set kp [0..]` | Stelt de proportionele PID-waarde in |
| `set ki [0..]` | Stelt de integrale PID-waarde in |
| `set kd [0..]` | Stelt de afgeleide PID-waarde in |
| `calibrate black` | Kalibreert de sensor voor een donker of zwart oppervlak |
| `calibrate white` | Kalibreert de sensor voor een licht of wit oppervlak |

Gebruik numerieke waarden binnen de aangegeven bereiken.

## Kalibratie

Voer de kalibratie uit op een vlak oppervlak:

1. Plaats de sensor volledig boven een zwarte lijn of een donker oppervlak.
2. Voer `calibrate black` uit.
3. Plaats de sensor volledig buiten de lijn, boven een wit of licht oppervlak.
4. Voer `calibrate white` uit.
5. Verifieer dat de waarden stabiel zijn voordat u de robot laat starten.

Herhaal de kalibratie wanneer de lichtomstandigheden veranderen of wanneer de gemeten waarden niet meer betrouwbaar zijn.

## Instellingen

De stabiele instellingswaarden zijn nog niet ingevuld in de beschikbare README. Mogelijke instellingen om te testen zijn:

```text
set cycle [µs]
set power [0..255]
set diff [0..1]
set kp [waarde]
set ki [waarde]
set kd [waarde]
```

Pas steeds één instelling tegelijk aan en voer daarna een `stop` en `start` uit om het effect te testen.

## Starten en stoppen

- Zet de robot op het circuit voordat u `start` uitvoert.
- Gebruik de start/stop-knop op de robot om de motoren te starten of stoppen.
- Controleer of het circuit vrij is van obstakels.
- Gebruik altijd `stop` of de fysieke knop voordat u de robot opneemt of aanpast.
- Druk bij een onvoorspelbare beweging onmiddellijk op de stopknop en voer daarna `stop` uit.

## Problemen oplossen

| Probleem | Mogelijke oplossing |
|---|---|
| Robot start niet | Controleer de voeding, batterijen en start/stop-knop |
| Robot volgt geen lijn | Voer opnieuw `calibrate black` en `calibrate white` uit |
| Robot slaat over of reageert te snel | Verlaag `set power` of pas de PID-waarden aan |
| Motorkracht is ongelijk | Controleer `set diff` en de motorverbindingen |
| Geen draadloze verbinding | Controleer de voeding, verbindinginstellingen en afstand |
| Robot stopt onverwachts | Controleer batterijspanning, kabels en foutmeldingen in debug-modus |

Schakel voor uitgebreidere foutdiagnose de debugmodus in:

```text
debug on
```
