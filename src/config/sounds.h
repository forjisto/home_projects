#pragma once
#include <Arduino.h>
#include <stdint.h>
#include "pins.h"

namespace SetSound
{
    constexpr int DURATION_MS = 1000;                                             // длительность
    constexpr int DURATION_TONE_MS = 40;                                          // длительность тона
    constexpr int DURATION_LIGHTING_LED_MS = 40;                                  // длительность свечения индикаторонорго светодиода
    constexpr int PAUSE_MS = 100;                                                 // пауза между звуками
    constexpr int FREQ_HZ = 1900;                                                 // частота баззера
    constexpr int FREQ_INTERVAL_HZ = 300;                                         // величина на которую изменяется частота баззера
    constexpr float DURATION_SESSION_SOUND_MS = (DURATION_MS - 2 * PAUSE_MS) / 3; // длительность одного сигнала из 3х
    constexpr int TONE_1 = FREQ_HZ + FREQ_INTERVAL_HZ;                            // тон выше
    constexpr int TONE_2 = FREQ_HZ + 2 * FREQ_INTERVAL_HZ;                        // тон еще выше
}

// звук приветсвия(запуска)
void start_sound_welcome()
{
    tone(Indication::BUZZER, SetSound::FREQ_HZ, SetSound::DURATION_SESSION_SOUND_MS);
    delay(SetSound::PAUSE_MS);

    tone(Indication::BUZZER, SetSound::TONE_1, SetSound::DURATION_SESSION_SOUND_MS);
    delay(SetSound::PAUSE_MS);

    tone(Indication::BUZZER, SetSound::TONE_2, SetSound::DURATION_SESSION_SOUND_MS);
    delay(SetSound::PAUSE_MS);

    noTone(Indication::BUZZER);
    digitalWrite(Indication::LED_BASE_BOARD, LOW); // инвертированный светодиод
}

//  мелодии включения с индикацией
void set_melody_on()
{
    tone(Indication::BUZZER, SetSound::FREQ_HZ, SetSound::DURATION_TONE_MS);              // пик 1
    led_base_board(Indication::LED_BASE_BOARD, HIGH, SetSound::DURATION_LIGHTING_LED_MS); // вспышка 1 на плате вкл
    delay(10.0);

    led_base_board(Indication::LED_BASE_BOARD, LOW, 200);
    tone(Indication::BUZZER, SetSound::FREQ_HZ, SetSound::DURATION_TONE_MS); // пик 2

    led_base_board(Indication::LED_BASE_BOARD, HIGH, SetSound::DURATION_LIGHTING_LED_MS);
    led_base_board(Indication::LED_BASE_BOARD, LOW, 0);
}

// мелодии выключения с индикацией
void set_melody_off()
{
    tone(Indication::BUZZER, SetSound::FREQ_HZ, 200.0);
    led_base_board(Indication::LED_BASE_BOARD, HIGH, 400);
    led_base_board(Indication::LED_BASE_BOARD, LOW, 0);
}

void enable_sound(bool val)
{
    if (val)
        set_melody_on();
    else
        set_melody_off();
}