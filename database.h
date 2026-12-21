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

// To read the latest Session info: Used in App dashboard to update the 'Last Sessionn' container
bool getLatestSession(GameSession &latestSession);

// To read the Time spent in Sessions; return total seconds 
bool getTotalGameTime(uint64_t &totalGameTime);