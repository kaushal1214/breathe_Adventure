#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>
#include <lvgl.h>
#include <stdint.h>
#include <cstring>

#ifndef SETTINGS_SCREEN_H
#define SETTINGS_SCREEN_H

#define DE_LANGUAGE_FILE "S:/languages/settings_screen/DE.json"
#define EN_LANGUAGE_FILE "S:/languages/settings_screen/EN.json"
#define HI_LANGUAGE_FILE "S:/languages/settings_screen/HI.json"

struct GameSession
{
    uint32_t sessionID;
    uint32_t gameTime;
    uint32_t score;
    float avgPressure;
};

// Gender: 1 => MALE 2 => FEMALE
// Language: 1=> ENGLISH 2=> GERMAN 3=> HINDI 
struct UserProfile
{
    char name[20];
    uint8_t age;
    uint8_t gender;
    uint8_t language;
    uint8_t difficulty;
};
bool getUserProfile( UserProfile& profile);
bool saveUserProfile(const UserProfile& profile);

bool saveGameSession(const GameSession& session);
uint32_t getNextSessionID();

// To read the latest Session info: Used in App dashboard to update the 'Last Sessionn' container
bool getLatestSession(GameSession &latestSession);

// To read the Time spent in Sessions; return total seconds 
bool getTotalGameTime(uint64_t &totalGameTime);

// To load the Language file with given keys as JSON document
bool loadLanguageFile(const char* filename, JsonDocument& languageDoc);

#endif