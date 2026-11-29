#pragma once

#include <stdint.h>

struct GameSession
{
    uint32_t sessionID;
    uint32_t gameTime;
    uint32_t score;
    float avgPressure;
};

bool saveGameSession(const GameSession& session);
uint32_t getNextSessionID();