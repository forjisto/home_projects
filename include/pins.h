
#pragma once
#include <stdint.h>
#include <Arduino.h>

// любая индикация
namespace Indicator
{

    namespace Sound
    {
        constexpr uint8_t BUZZER = D10; // звуковая индикация
    }

    namespace Light
    {
        constexpr uint8_t BASE_BOARD = D13; // светодиод на основной плате
        constexpr uint8_t GREEN = D12;      // состояние: OFF
        constexpr uint8_t RED = D11;        // состояние: ON
        // constexpr uint8_t YELLOW = D8;      // выключен по таймеру

        // функция настройки включения светодиодов показывающих статус насоса
        void statePump(uint8_t val)
        {
            digitalWrite(Indicator::Light::BASE_BOARD, val);
            digitalWrite(Indicator::Light::RED, val);
            digitalWrite(Indicator::Light::GREEN, !val);
        }
        // свнтодиод на плате
        void ledBaseBoard(int pin, int var, unsigned long duration)
        {
            digitalWrite(pin, var);
            delay(duration);
        }
    }

}

// о реле
namespace RelayModule
{
    constexpr uint8_t RELAY = D9;
    bool state = false; // состояние реле

    // релейный модуль
    void relay(bool val)
    {
        digitalWrite(RelayModule::RELAY, val);
    }

    // режим насоса
    enum PumpMode
    {
        OFF,
        ON
    };

}

// кнопка управления
namespace Switch
{
    // все кнопки управления
    namespace Buttons
    {
        constexpr int BUTTON_CONTROL_PANEL = D7; // кнопка на плате упраления
        constexpr int BUTTON_BASE_BOARD = D7;    // кнопка на основной плате
    }

    // длительности связанные с чтением кнопки
    namespace Duration
    {
        constexpr int BOUNCE_TIME_MS_DEFAULT_60 = 60;               // значение по умолчанию примерно 60-150 ms
        constexpr int DOUBLE_TIME_MS_DEFAULT_1300 = 1300;           // значение по умолчанию
        constexpr int BOUNCE_TIME_MS = 100;                         // от дребезга
        constexpr int DOUBLE_TIME_MS = DOUBLE_TIME_MS_DEFAULT_1300; // 1300 . время после после которого нажатие можно считать двойным
    }

    // тип нажатий кнопки
    enum class Signal
    {
        NONE,        // нет нажатия
        COMMAND_OFF, // одно нажатие
        COMMAND_ON   // двойное нажатие
    };

}

// состояние кнопки
struct ConfigStateSwitch
{
    unsigned long on_time = 0;         // время вкоючения
    unsigned long last_swith_time = 0; // время последенего нажатия
    bool reading = false;              // текущее сотояние
    bool last_reading = false;         // флаг последнего состояния
    bool single = false;               // флаг одиночного нажатия
    bool multi = false;                // флаг двойного нажатия
    bool turbo_off = false;            // флаг корректровки для быстрого отключения
};

// состояние кнопки
ConfigStateSwitch StateSwitch;
