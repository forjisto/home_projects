#pragma once

// таймер для насоса
namespace TimerPump
{
    constexpr unsigned long SET_DURATION_MINUTES = 1; // длительность таймера в минутах
    unsigned long createdTime = 0;                    // хранилище времени
    bool state;                                       // состояние таймера

    unsigned long settingDurationInMinutes(unsigned long minutes)
    {
        constexpr unsigned long MIN_TO_MS = 60 * 1000U; // число для конвертации минут в мс

        // итоговая длительность в мс
        // Для изменеyия времени измените SET_DURATION_MINUTES
        unsigned long duration_ms = minutes * MIN_TO_MS;

        return duration_ms;
    }

}