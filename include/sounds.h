#pragma once
#include <Arduino.h>

#include "pins.h"

namespace Sound
{
    namespace Set
    {
        constexpr int DURATION_MS = 1000;                                             // длительность
        constexpr int DURATION_TONE_MS = 40;                                          // длительность тона
        constexpr int DURATION_LIGHTING_LED_MS = 40;                                  // длительность свечения индикаторонорго светодиода
        constexpr int PAUSE_MS = 100;                                                 // пауза между звуками
        constexpr int FREQ_HZ = 1900;                                                 // частота баззера
        constexpr int FREQ_INTERVAL_HZ = 300;                                         // величина на которую изменяется частота баззера для создания тона
        constexpr float DURATION_SESSION_SOUND_MS = (DURATION_MS - 2 * PAUSE_MS) / 3; // длительность одного сигнала из 3х
        constexpr int FREQ_TONE_1_HZ = FREQ_HZ + FREQ_INTERVAL_HZ;                    // тон выше
        constexpr int FREQ_TONE_2_HZ = FREQ_HZ + 2 * FREQ_INTERVAL_HZ;
    }

    namespace Play
    {

        // звук приветсвия(запуска)
        void startSound()
        {
            tone(Indicator::Sound::BUZZER, Set::FREQ_HZ, Set::DURATION_SESSION_SOUND_MS);
            delay(Set::PAUSE_MS);

            tone(Indicator::Sound::BUZZER, Set::FREQ_TONE_1_HZ, Set::DURATION_SESSION_SOUND_MS);
            delay(Set::PAUSE_MS);

            tone(Indicator::Sound::BUZZER, Set::FREQ_TONE_2_HZ, Set::DURATION_SESSION_SOUND_MS);
            delay(Set::PAUSE_MS);

            noTone(Indicator::Sound::BUZZER);
            digitalWrite(Indicator::Light::BASE_BOARD, LOW); // инвертированный светодиод
        }

        //  мелодии включения с индикацией
        void melodyOn()
        {
            tone(Indicator::Sound::BUZZER, Set::FREQ_HZ, Set::DURATION_TONE_MS);                               // пик 1
            Indicator::Light::ledBaseBoard(Indicator::Light::BASE_BOARD, HIGH, Set::DURATION_LIGHTING_LED_MS); // вспышка 1 на плате вкл
            delay(10.0);

            Indicator::Light::ledBaseBoard(Indicator::Light::BASE_BOARD, LOW, 200);
            tone(Indicator::Sound::BUZZER, Set::FREQ_HZ, Set::DURATION_TONE_MS); // пик 2

            Indicator::Light::ledBaseBoard(Indicator::Light::BASE_BOARD, HIGH, Set::DURATION_LIGHTING_LED_MS);
            Indicator::Light::ledBaseBoard(Indicator::Light::BASE_BOARD, LOW, 0);
        }

        // мелодии выключения с индикацией
        void melodyOff()
        {
            tone(Indicator::Sound::BUZZER, Set::FREQ_HZ, 200.0);
            Indicator::Light::ledBaseBoard(Indicator::Light::BASE_BOARD, HIGH, 400);
            Indicator::Light::ledBaseBoard(Indicator::Light::BASE_BOARD, LOW, 0);
        }

        void enableSound(bool val)
        {
            if (val)
                melodyOn();
            else
                melodyOff();
        }
    }

}
