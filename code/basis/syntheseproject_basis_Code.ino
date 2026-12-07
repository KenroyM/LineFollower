#include "SerialCommand.h"
#include "EEPROMAnything.h"

#define SerialPort Serial
#define Baudrate 9600

const int buttonPin = 12;
const int statusLedPin = 13;
const unsigned long debounceDelay = 50;

SerialCommand sCmd(SerialPort);
bool debug = false;
bool running = false;
unsigned long previous = 0;
unsigned long calculationTime = 0;
unsigned long lastDebounceTime = 0;

volatile bool buttonInterruptFlag = false;
int lastButtonReading = LOW;
int buttonState = LOW;

const int sensor[] = {A0, A1, A2, A3, A4, A5, A6, A7};

struct param_t
{
  unsigned long cycleTime;
  int black[8];
  int white[8];
  /* andere parameters die in het eeprom geheugen moeten opgeslagen worden voeg je hier toe ... */
} params;

void setup()
{
  SerialPort.begin(Baudrate);

  sCmd.addCommand("set", onSet);
  sCmd.addCommand("debug", onDebug);
  sCmd.addCommand("calibrate", onCalibrate);
  sCmd.addCommand("start", onStart);
  sCmd.addCommand("stop", onStop);
  sCmd.setDefaultHandler(onUnknownCommand);

  EEPROM_readAnything(0, params);

  pinMode(statusLedPin, OUTPUT);
  pinMode(buttonPin, INPUT);  // Externe pull-down: ingedrukt = HIGH
  digitalWrite(statusLedPin, HIGH);  // Start veilig in gestopte toestand

  // Pin-change interrupt voor D12 / PCINT4 op Arduino Nano/Uno (ATmega328P).
  PCICR |= (1 << PCIE0);
  PCMSK0 |= (1 << PCINT4);

  SerialPort.println("ready");
}

void loop()
{
  // Blijf seriële opdrachten verwerken, ook wanneer het programma gestopt is.
  sCmd.readSerial();
  updateButton();
  digitalWrite(statusLedPin, running ? LOW : HIGH);

  // In debugmodus worden sensoren ook gelezen wanneer het systeem gestopt is.
  if (!running && !debug)
  {
    return;
  }

  unsigned long current = micros();
  if (current - previous >= params.cycleTime)
  {
    previous = current;
    long normalised[8];

    for (int i = 0; i < 8; i++)
    {
      normalised[i] = map(
        analogRead(sensor[i]),
        params.black[i],
        params.white[i],
        0,
        1000
      );
    }

    int index = 0;
    for (int i = 1; i < 8; i++)
    {
      if (normalised[i] < normalised[index])
      {
        index = i;
      }
    }

    float position;
    if (index == 0)
    {
      position = -30;
    }
    else if (index == 7)
    {
      position = 30;
    }
    else
    {
      int sNul = normalised[index];
      int sMinEen = normalised[index - 1];
      int sPlusEen = normalised[index + 1];

      float b = ((float)(sPlusEen - sMinEen)) / 2;
      float a = sPlusEen - b - sNul;

      if (a == 0)
      {
        position = (index - 3.5) * 10;
      }
      else
      {
        position = -b / (2 * a);
        position += index - 3.5;
        position *= 10;
      }
    }

    if (debug)
    {
      SerialPort.print("normalised values: ");
      for (int i = 0; i < 8; i++)
      {
        SerialPort.print(normalised[i]);
        SerialPort.print(" ");
      }
      SerialPort.println();
      SerialPort.print("positie: ");
      SerialPort.println(position);
    }

    unsigned long difference = micros() - current;
    if (difference > calculationTime)
    {
      calculationTime = difference;
    }
  }
}

void updateButton()
{
  // De ISR zet alleen deze vlag; timing en ontdendering gebeuren in de loop.
  if (buttonInterruptFlag)
  {
    buttonInterruptFlag = false;
    lastDebounceTime = millis();
  }

  int reading = digitalRead(buttonPin);

  if (reading != lastButtonReading)
  {
    lastDebounceTime = millis();
  }

  if (millis() - lastDebounceTime >= debounceDelay && reading != buttonState)
  {
    buttonState = reading;

    // Wissel de toestand eenmaal bij een stabiele HIGH-overgang (indrukken).
    if (buttonState == HIGH)
    {
      running = !running;
      SerialPort.println(running ? "started" : "stopped");
    }
  }

  lastButtonReading = reading;
}

ISR(PCINT0_vect)
{
  buttonInterruptFlag = true;
}

void onUnknownCommand(char *command)
{
  SerialPort.print("unknown command: \"");
  SerialPort.print(command);
  SerialPort.println("\"");
}

void onStart()
{
  running = true;
  SerialPort.println("started");
}

void onStop()
{
  running = false;
  SerialPort.println("stopped");
}

void onSet()
{
  char *param = sCmd.next();
  char *value = sCmd.next();

  if (param == NULL || value == NULL)
  {
    SerialPort.println("usage: set cycle <microseconds>");
    return;
  }

  if (strcmp(param, "cycle") == 0)
  {
    params.cycleTime = atol(value);
    EEPROM_writeAnything(0, params);
  }
  else
  {
    SerialPort.println("unknown parameter");
  }
}

void onDebug()
{
  char *value = sCmd.next();

  if (value != NULL && strcmp(value, "on") == 0)
  {
    debug = true;
  }
  else if (value != NULL && strcmp(value, "off") == 0)
  {
    debug = false;
  }
  else if (value != NULL)
  {
    SerialPort.println("usage: debug on|off");
    return;
  }

  SerialPort.print("debug: ");
  SerialPort.println(debug ? "on" : "off");

  if (debug)
  {
    SerialPort.print("cycle time: ");
    SerialPort.println(params.cycleTime);

    SerialPort.print("black: ");
    for (int i = 0; i < 8; i++)
    {
      SerialPort.print(params.black[i]);
      SerialPort.print(" ");
    }
    SerialPort.println();

    SerialPort.print("white: ");
    for (int i = 0; i < 8; i++)
    {
      SerialPort.print(params.white[i]);
      SerialPort.print(" ");
    }
    SerialPort.println();

    SerialPort.print("calculation time: ");
    SerialPort.println(calculationTime);
    calculationTime = 0;
  }
}

void onCalibrate()
{
  char *param = sCmd.next();

  if (param == NULL)
  {
    SerialPort.println("usage: calibrate black|white");
    return;
  }

  if (strcmp(param, "black") == 0)
  {
    SerialPort.print("start calibrating black...");
    for (int i = 0; i < 8; i++)
    {
      params.black[i] = analogRead(sensor[i]);
    }
    SerialPort.println("done");
  }
  else if (strcmp(param, "white") == 0)
  {
    SerialPort.print("start calibrating white...");
    for (int i = 0; i < 8; i++)
    {
      params.white[i] = analogRead(sensor[i]);
    }
    SerialPort.println("done");
  }
  else
  {
    SerialPort.println("usage: calibrate black|white");
    return;
  }

  EEPROM_writeAnything(0, params);
}
