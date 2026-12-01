#include <Arduino.h>

#include "pins.h"
#include "sounds.h"
#include "timer.h"

// управление  насосом и индикацией
void settingPumpAndIndication(bool val)
{
  Indicator::Light::statePump(val);
  Sound::Play::enableSound(val);
  RelayModule::relay(val);
}

// функция читающая состояние кнопки и возвращяющая значения для передачи в функцию исполнителя
Switch::Signal getSignal()
{
  StateSwitch.reading = (digitalRead(Switch::Buttons::BUTTON_CONTROL_PANEL) ||
                         digitalRead(Switch::Buttons::BUTTON_BASE_BOARD));

  // нажал и последнее_состояние
  if (StateSwitch.reading &&
      !StateSwitch.last_reading)
  {
    Serial.println("нажал кнопку");
    StateSwitch.on_time = millis(); // делаем ометку времени когда нажалось
  }

  // отпустил и теперь отпущена_кнока и состояние Нажал есть
  if (!StateSwitch.reading &&
      StateSwitch.last_reading)
  {
    Serial.println("отпустил");

    // находим разницу между сейчас и пенрвым нажатием
    // если нажатие болше BOUNCE_TIME_MS, то
    if (
        (millis() - StateSwitch.on_time) >
        Switch::Duration::BOUNCE_TIME_MS)
    {
      // если разница между сейчас и позледним нажатием больше ОКНА ДВОЙНОГО НАЖАТИЯ, то
      if (
          (millis() - StateSwitch.last_swith_time) >=
          Switch::Duration::DOUBLE_TIME_MS)
      { // module Single
        // запоминаем когда это было
        StateSwitch.last_swith_time = millis();
        Serial.println("- single");
      }
      // если между сейчас и последним нажатием прошло меньше времени, то
      else
      { // module Double
        // запоминаем когда это было
        StateSwitch.last_swith_time = millis();
        StateSwitch.single = false;
        StateSwitch.multi = true;

        Serial.println("-- double");
      }
    }
  }
  StateSwitch.last_reading = StateSwitch.reading;

  // включение
  bool condition_on = (StateSwitch.multi && !RelayModule::state);
  // ВЫКЛ
  bool condition_off = (StateSwitch.single &&
                        RelayModule::state &&
                        StateSwitch.reading);

  if (condition_on)
  {
    StateSwitch.single = true;
    StateSwitch.multi = false;
    return Switch::Signal::COMMAND_ON;
  }

  if (condition_off)
  {
    return Switch::Signal::COMMAND_OFF;
  }

  return Switch::Signal::NONE;
}

// управление насосом
void setPumpMode(RelayModule::PumpMode mode)
{
  switch (mode)
  {
  case RelayModule::OFF:
    settingPumpAndIndication(false);
    RelayModule::state = false;
    Serial.println("таймер выкл");
    break;

  case RelayModule::ON:
    settingPumpAndIndication(true);
    RelayModule::state = true;
    Serial.println("таймер запушен");
    break;
  }
}

// функция исполнитель. включаеет насос
void handleButton(Switch::Signal command)
{
  switch (command)
  {
  case Switch::Signal::COMMAND_OFF:
    setPumpMode(RelayModule::OFF);
    TimerPump::state = false;
    TimerPump::createdTime = 0;
    break;

  case Switch::Signal::COMMAND_ON:
    setPumpMode(RelayModule::ON);
    TimerPump::state = true;
    TimerPump::createdTime = millis();
    break;

  case Switch::Signal::NONE:
    break;
  }
}
// проверка таймера и действие когда время вышло
void chekTimer()
{
  if ((millis() - TimerPump::createdTime) >=
          TimerPump::settingDurationInMinutes(TimerPump::SET_DURATION_MINUTES) &&
      TimerPump::state)
    handleButton(Switch::Signal::COMMAND_OFF); // выключаем
}

void setup()
{
  Serial.begin(9600);
  delay(500);

  pinMode(Indicator::Light::BASE_BOARD, OUTPUT);
  pinMode(Indicator::Light::GREEN, OUTPUT);
  pinMode(Indicator::Light::RED, OUTPUT);
  pinMode(Indicator::Sound::BUZZER, OUTPUT);

  pinMode(RelayModule::RELAY, OUTPUT);

  pinMode(Switch::Buttons::BUTTON_CONTROL_PANEL, INPUT);
  pinMode(Switch::Buttons::BUTTON_BASE_BOARD, INPUT);

  Indicator::Light::statePump(LOW);
  Sound::Play::startSound();
}

void loop()
{
  chekTimer();
  Switch::Signal command = getSignal();
  if (command != Switch::Signal::NONE)
    handleButton(command);
}
