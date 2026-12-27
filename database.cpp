#include "database.h"

#define GAME_SESSION_FILE "S:/game_sessions.json"
#define USER_PROFILE_FILE "S:/userProfile.json"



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

#define MAX_JSON_SIZE 65536

// Returns true if a session was found.
// Output is stored in latestSession.
bool getLatestSession(GameSession &latestSession)
{
    lv_fs_file_t file;

    // Open JSON file using LVGL 9 filesystem
    lv_fs_res_t res = lv_fs_open(
        &file,
        GAME_SESSION_FILE,
        LV_FS_MODE_RD
    );

    if (res != LV_FS_RES_OK)
    {
        Serial.println("Error opening JSON file");
        return false;
    }

    // Move to end to determine file size
    res = lv_fs_seek(
        &file,
        0,
        LV_FS_SEEK_END
    );

    if (res != LV_FS_RES_OK)
    {
        lv_fs_close(&file);
        return false;
    }

    uint32_t fileSize = 0;

    res = lv_fs_tell(
        &file,
        &fileSize
    );

    if (res != LV_FS_RES_OK ||
        fileSize == 0 ||
        fileSize > MAX_JSON_SIZE)
    {
        lv_fs_close(&file);
        Serial.println("Invalid JSON file size");
        return false;
    }

    // Return to beginning
    res = lv_fs_seek(
        &file,
        0,
        LV_FS_SEEK_SET
    );

    if (res != LV_FS_RES_OK)
    {
        lv_fs_close(&file);
        return false;
    }

    // Allocate memory for JSON data
    char* jsonBuffer = (char*)malloc(fileSize + 1);

    if (jsonBuffer == nullptr)
    {
        lv_fs_close(&file);
        Serial.println("Memory allocation failed");
        return false;
    }

    // Read complete file
    uint32_t totalRead = 0;

    while (totalRead < fileSize)
    {
        uint32_t bytesRead = 0;

        res = lv_fs_read(
            &file,
            jsonBuffer + totalRead,
            fileSize - totalRead,
            &bytesRead
        );

        if (res != LV_FS_RES_OK || bytesRead == 0)
        {
            free(jsonBuffer);
            lv_fs_close(&file);

            Serial.println("JSON read failed");
            return false;
        }

        totalRead += bytesRead;
    }

    jsonBuffer[totalRead] = '\0';

    lv_fs_close(&file);

    // Parse JSON using ArduinoJson 7
    JsonDocument doc;

    DeserializationError error =
        deserializeJson(doc, jsonBuffer, totalRead);

    free(jsonBuffer);

    if (error)
    {
        Serial.printf(
            "JSON Error: %s\n",
            error.c_str()
        );

        return false;
    }

    // Get JSON array
    JsonArray sessions = doc.as<JsonArray>();

    if (sessions.isNull())
    {
        Serial.println("Invalid JSON array");
        return false;
    }

    bool found = false;

    // Find highest Session ID
    for (JsonObject session : sessions)
    {
        JsonVariant idValue = session["sessionID"];
        
        // Reject negative, missing or invalid IDs
        if (!idValue.is<uint32_t>())
            continue;

        uint32_t id = idValue.as<uint32_t>();

        if (!found || id > latestSession.sessionID)
        {
            latestSession.sessionID = id;

            latestSession.gameTime =
                session["gameTime"] | 0U;

            latestSession.score =
                session["score"] | 0U;

            latestSession.avgPressure =
                session["avgPressure"] | 0.0f;

            found = true;
        }
    }

    return found;
}

bool getTotalGameTime(uint64_t &totalGameTime)
{
    totalGameTime = 0;

    lv_fs_file_t file;

    // Open JSON file using LVGL 9 filesystem
    lv_fs_res_t res = lv_fs_open(
        &file,
        GAME_SESSION_FILE,
        LV_FS_MODE_RD
    );

    if (res != LV_FS_RES_OK)
    {
        Serial.println("Failed to open JSON file");
        return false;
    }

    // Get file size
    res = lv_fs_seek(
        &file,
        0,
        LV_FS_SEEK_END
    );

    uint32_t fileSize = 0;

    if (res == LV_FS_RES_OK)
        res = lv_fs_tell(&file, &fileSize);

    if (res != LV_FS_RES_OK ||
        fileSize == 0 ||
        fileSize > MAX_JSON_SIZE)
    {
        lv_fs_close(&file);
        return false;
    }

    // Return to beginning
    res = lv_fs_seek(
        &file,
        0,
        LV_FS_SEEK_SET
    );

    if (res != LV_FS_RES_OK)
    {
        lv_fs_close(&file);
        return false;
    }

    // Allocate memory
    char* jsonBuffer = (char*)malloc(fileSize + 1);

    if (jsonBuffer == nullptr)
    {
        lv_fs_close(&file);
        return false;
    }

    // Read JSON file
    uint32_t totalRead = 0;

    while (totalRead < fileSize)
    {
        uint32_t bytesRead = 0;

        res = lv_fs_read(
            &file,
            jsonBuffer + totalRead,
            fileSize - totalRead,
            &bytesRead
        );

        if (res != LV_FS_RES_OK || bytesRead == 0)
        {
            free(jsonBuffer);
            lv_fs_close(&file);
            return false;
        }

        totalRead += bytesRead;
    }

    jsonBuffer[totalRead] = '\0';

    lv_fs_close(&file);

    // Parse JSON using ArduinoJson 7
    JsonDocument doc;

    DeserializationError error =
        deserializeJson(doc, jsonBuffer, totalRead);

    free(jsonBuffer);

    if (error)
    {
        Serial.printf(
            "JSON Error: %s\n",
            error.c_str()
        );

        return false;
    }

    JsonArray sessions = doc.as<JsonArray>();

    if (sessions.isNull())
    {
        Serial.println("Invalid JSON array");
        return false;
    }

    // Calculate total game time
    for (JsonObject session : sessions)
    {
        JsonVariant timeValue = session["gameTime"];

        if (!timeValue.is<uint32_t>())
            continue;

        totalGameTime += timeValue.as<uint32_t>();
    }

    return true;
}

// To save user profile
bool saveUserProfile(const UserProfile& profile)
{
    JsonDocument doc;

    doc["name"] = profile.name;
    doc["age"] = profile.age;
    doc["gender"] = profile.gender;
    doc["language"] = profile.language;
    doc["difficulty"] = profile.difficulty;

    String jsonData;
    serializeJson(doc, jsonData);

    lv_fs_file_t file;

    lv_fs_res_t res = lv_fs_open(
        &file,
        USER_PROFILE_FILE,
        LV_FS_MODE_WR
    );

    if (res != LV_FS_RES_OK)
    {
        Serial.println("Failed to open user profile file");
        return false;
    }

    uint32_t bytesWritten = 0;

    res = lv_fs_write(
        &file,
        jsonData.c_str(),
        jsonData.length(),
        &bytesWritten
    );

    lv_fs_res_t closeRes = lv_fs_close(&file);

    if (res != LV_FS_RES_OK ||
        bytesWritten != jsonData.length() ||
        closeRes != LV_FS_RES_OK)
    {
        Serial.println("Failed to save user profile");
        return false;
    }

    Serial.println("User profile saved successfully");

    return true;
}

// To read user Profile
bool getUserProfile( UserProfile& profile)
{
    lv_fs_file_t file;

    lv_fs_res_t res = lv_fs_open(
        &file,
        USER_PROFILE_FILE,
        LV_FS_MODE_RD
    );

    if (res != LV_FS_RES_OK)
    {
        Serial.println("Failed to open user profile");
        return false;
    }

    // Determine file size
    res = lv_fs_seek(&file, 0, LV_FS_SEEK_END);

    uint32_t fileSize = 0;

    if (res == LV_FS_RES_OK)
        res = lv_fs_tell(&file, &fileSize);

    if (res != LV_FS_RES_OK ||
        fileSize == 0 ||
        fileSize > 4096)
    {
        lv_fs_close(&file);
        return false;
    }

    res = lv_fs_seek(&file, 0, LV_FS_SEEK_SET);

    if (res != LV_FS_RES_OK)
    {
        lv_fs_close(&file);
        return false;
    }

    char* buffer = (char*)malloc(fileSize + 1);

    if (buffer == nullptr)
    {
        lv_fs_close(&file);
        return false;
    }

    uint32_t totalRead = 0;

    while (totalRead < fileSize)
    {
        uint32_t bytesRead = 0;

        res = lv_fs_read(
            &file,
            buffer + totalRead,
            fileSize - totalRead,
            &bytesRead
        );

        if (res != LV_FS_RES_OK || bytesRead == 0)
        {
            free(buffer);
            lv_fs_close(&file);
            return false;
        }

        totalRead += bytesRead;
    }

    buffer[totalRead] = '\0';

    lv_fs_close(&file);

    JsonDocument doc;

    DeserializationError error =
        deserializeJson(doc, buffer, totalRead);

    free(buffer);

    if (error)
    {
        Serial.printf("JSON Error: %s\n", error.c_str());
        return false;
    }

    if (!doc.is<JsonObject>())
        return false;

    UserProfile temp;

    const char* name = doc["name"] | "";
    strncpy(temp.name, name, sizeof(temp.name) - 1);
    temp.name[sizeof(temp.name) - 1] = '\0';
    temp.age = doc["age"] | 0;
    temp.gender = doc["gender"] | 0;
    temp.language = doc["language"] | 0;
    temp.difficulty = doc["difficulty"] | 0;

    profile = temp;

    return true;
}


// To read the Language file

bool loadLanguageFile(const char* filename, JsonDocument& languageDoc)
{
    lv_fs_file_t file;

    lv_fs_res_t res = lv_fs_open(
        &file,
        filename,
        LV_FS_MODE_RD
    );

    
    if (res != LV_FS_RES_OK)
        return false;

    char buffer[4096];

    uint32_t bytesRead = 0;
    uint32_t totalRead = 0;

    while (totalRead < sizeof(buffer) - 1)
    {
        res = lv_fs_read(
            &file,
            buffer + totalRead,
            sizeof(buffer) - 1 - totalRead,
            &bytesRead
        );

        if (res != LV_FS_RES_OK)
        {
            lv_fs_close(&file);
            return false;
        }

        if (bytesRead == 0)
            break;

        totalRead += bytesRead;
    }

    // Reject files that exceed the buffer capacity
    if (totalRead == sizeof(buffer) - 1)
    {
        char extra;
        uint32_t extraRead = 0;

        res = lv_fs_read(&file, &extra, 1, &extraRead);

        if (res != LV_FS_RES_OK || extraRead != 0)
        {
            lv_fs_close(&file);
            return false;
        }
    }

    lv_fs_res_t closeRes = lv_fs_close(&file);

    if (closeRes != LV_FS_RES_OK || totalRead == 0)
        return false;

    buffer[totalRead] = '\0';

    JsonDocument tempDoc;

    DeserializationError error =
        deserializeJson(tempDoc, buffer, totalRead);

    if (error || !tempDoc.is<JsonObject>())
        return false;

    languageDoc = std::move(tempDoc);
    
    const char* lable = languageDoc["setting"];
    Serial.printf("Setting: %s\n", lable);

    return true;
}