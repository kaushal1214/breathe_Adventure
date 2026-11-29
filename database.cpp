#include "database.h"

#include <lvgl.h>
#include <ArduinoJson.h>

#define GAME_SESSION_FILE "S:/game_sessions.json"

bool saveGameSession(const GameSession& session)
{
    JsonDocument doc;

    /*
     * Open existing file
     */
    lv_fs_file_t file;

    lv_fs_res_t res =
        lv_fs_open(&file,
                   GAME_SESSION_FILE,
                   LV_FS_MODE_RD);

    if(res == LV_FS_RES_OK)
    {
        uint32_t fileSize = 0;

        lv_fs_seek(&file, 0, LV_FS_SEEK_END);
        lv_fs_tell(&file, &fileSize);
        lv_fs_seek(&file, 0, LV_FS_SEEK_SET);

        if(fileSize > 0)
        {
            char *buffer = new char[fileSize + 1];

            uint32_t bytesRead = 0;

            lv_fs_read(&file,
                       buffer,
                       fileSize,
                       &bytesRead);

            buffer[bytesRead] = '\0';

            deserializeJson(doc, buffer);

            delete[] buffer;
        }

        lv_fs_close(&file);
    }

    /*
     * Create array if file doesn't exist
     */
    JsonArray sessions;

    if(doc.is<JsonArray>())
    {
        sessions = doc.as<JsonArray>();
    }
    else
    {
        doc.clear();
        sessions = doc.to<JsonArray>();
    }

    /*
     * Add session object
     */
    JsonObject obj = sessions.add<JsonObject>();

    obj["sessionID"]   = getNextSessionID();
    obj["gameTime"]    = session.gameTime;
    obj["score"]       = session.score;
    obj["avgPressure"] = session.avgPressure;

    /*
     * Serialize JSON to string
     */
    String jsonString;
    serializeJsonPretty(doc, jsonString);

    /*
     * Rewrite file
     */
    res = lv_fs_open(&file,
                     GAME_SESSION_FILE,
                     LV_FS_MODE_WR);

    if(res != LV_FS_RES_OK)
    {
        Serial.println("Cannot open JSON file for write");
        return false;
    }

    uint32_t bytesWritten = 0;

    lv_fs_write(&file,
                jsonString.c_str(),
                jsonString.length(),
                &bytesWritten);

    lv_fs_close(&file);

    Serial.printf("Session saved (%lu bytes)\n",
                  bytesWritten);

    return true;
}

uint32_t getNextSessionID()
{
    lv_fs_file_t file;

    lv_fs_res_t res =
        lv_fs_open(&file,
                   GAME_SESSION_FILE,
                   LV_FS_MODE_RD);

    if(res != LV_FS_RES_OK)
    {
        return 1;
    }

    uint32_t fileSize = 0;

    lv_fs_seek(&file, 0, LV_FS_SEEK_END);
    lv_fs_tell(&file, &fileSize);
    lv_fs_seek(&file, 0, LV_FS_SEEK_SET);

    if(fileSize == 0)
    {
        lv_fs_close(&file);
        return 1;
    }

    char *buffer = new char[fileSize + 1];

    uint32_t bytesRead = 0;

    lv_fs_read(&file,
               buffer,
               fileSize,
               &bytesRead);

    buffer[bytesRead] = '\0';

    lv_fs_close(&file);

    JsonDocument doc;

    DeserializationError err =
        deserializeJson(doc, buffer);

    delete[] buffer;

    if(err)
    {
        return 1;
    }

    JsonArray sessions = doc.as<JsonArray>();

    if(sessions.isNull() || sessions.size() == 0)
    {
        return 1;
    }

    JsonObject lastSession =
        sessions[sessions.size() - 1];

    return lastSession["sessionID"].as<uint32_t>() + 1;
}
