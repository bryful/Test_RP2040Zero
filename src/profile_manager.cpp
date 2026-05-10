#include "profile_manager.hpp" // プロファイル管理クラス

// =============================
// プリセットプロファイル定義
// =============================

static const String profileFileName = "/profiles.json"; // デフォルトプロファイルファイル名

// const String initJson = "{\"profiles\":[{\"name\":\"explorer\",\"color\":65535,\"keys\":[6,0,0,0,5,0,0,1,2,4,1,16,2,76,1,15,2,58,14,32,2,59,14,33,2,60,14,34,2,61,14,48,2,62,14,36,2,63,14,50,2,29,0,18,2,24,0,46,2,6,1,14,2,26,1,38,2,25,1,39,2,29,1,2],\"rotaries\":[0,0,0,0,49,0,0,0,0,0,0,0,49,0,0,0,0,0,0,0,49,0,0,0]},{\"name\":\"After Effects\",\"color\":31,\"keys\":[6,0,0,0,5,0,0,1,2,76,4,16,2,76,0,15,1,0,2,7,1,0,1,8,1,0,4,9,4,0,0,10,2,25,0,17,2,11,0,45,2,29,0,18,2,24,0,46,2,8,0,47,2,15,0,12,1,44,0,13,2,29,1,2],\"rotaries\":[45,9,0,0,35,2,74,0,75,78,0,0,19,0,0,0,0,0,0,0,49,0,0,0]},{\"name\":\"Photoshop\",\"color\":63488,\"keys\":[6,0,0,0,5,0,0,1,2,76,4,16,2,76,0,15,1,0,1,8,1,0,2,7,1,0,4,9,4,0,0,10,2,6,0,4,2,10,0,6,2,5,0,3,2,4,1,37,2,12,6,30,2,7,1,29,1,44,0,13,2,29,1,31],\"rotaries\":[30,31,0,0,19,0,0,0,47,48,0,0,20,0,0,0,87,86,1,1,18,0,0,0]},{\"name\":\"Illustrator\",\"color\":65504,\"keys\":[6,0,0,0,5,0,0,1,2,25,0,17,2,76,0,15,1,0,2,7,1,0,1,8,1,0,4,9,4,0,0,10,2,19,0,21,2,4,0,22,2,46,2,23,2,45,0,24,2,6,2,25,2,13,1,26,1,44,0,13,2,29,1,2],\"rotaries\":[46,45,1,1,18,2,39,1,0,0,0,0,19,2,30,6,47,48,0,0,20,0,0,0]},{\"name\":\"GIMP\",\"color\":2047,\"keys\":[6,0,0,0,5,0,0,1,2,54,1,16,2,76,0,15,1,0,2,7,1,0,1,8,1,0,4,9,4,0,0,10,2,19,0,3,2,17,0,4,2,8,2,5,2,5,2,6,2,21,0,11,2,9,0,12,1,44,0,13,2,29,1,2],\"rotaries\":[78,75,1,1,19,2,30,2,47,48,0,0,20,2,49,0,87,86,0,0,18,2,13,6]},{\"name\":\"Inkscape\",\"color\":63519,\"keys\":[6,0,0,0,5,0,0,1,2,17,0,17,2,76,0,15,1,0,2,7,1,0,1,8,1,0,4,9,4,0,0,10,2,5,0,21,2,4,0,27,2,7,0,28,2,24,0,6,2,29,0,11,2,23,0,28,1,44,0,13,2,29,1,2],\"rotaries\":[46,45,1,1,18,2,30,0,0,0,0,0,19,2,30,6,54,55,0,0,20,0,0,0]},{\"name\":\"FireAlpaca\",\"color\":64512,\"keys\":[6,0,0,0,5,0,0,1,2,73,0,16,2,76,0,15,1,0,2,7,1,0,1,8,1,0,4,9,4,0,0,10,2,5,0,3,2,5,2,4,2,8,0,5,2,10,0,6,2,16,0,11,2,15,0,12,1,44,0,13,2,29,1,2],\"rotaries\":[79,80,0,0,19,2,82,0,47,48,0,0,20,2,49,0,87,86,1,1,18,2,39,1]}]}";

// プロファイル定義
// 各プロファイルを個別に定義
static CompleteProfile explorerProfile = {
    "explorer",
    P_WHITE,
    P_BLACK,
    {{KEY, "Esc", P_RED, HID_KEY_ESCAPE, 0},
     {KEY, "Nxt", P_GREEN, HID_KEY_N, 0},
     {KEY, "fil", P_YELLOW, HID_KEY_R, 0},
     {KEY, "Del", P_SKYBLUE, HID_KEY_S, 0},
     {KEY, "Ctrl", P_ORANGE, 0, KEYBOARD_MODIFIER_LEFTCTRL},
     {KEY, "Shft", P_ORANGE, 0, KEYBOARD_MODIFIER_LEFTSHIFT},
     {KEY, "Alt", P_ORANGE, 0, KEYBOARD_MODIFIER_LEFTALT},
     {MOUSE_RIGHT_CLICK, "M-R", P_ORANGE, 0, 0},
     {KEY, "Br", P_RED, HID_KEY_B, 0},
     {KEY, "Pn", P_GREEN, HID_KEY_C, 0},
     {KEY, "S", P_YELLOW, HID_KEY_1, 0},
     {KEY, "V", P_SKYBLUE, HID_KEY_2, 0},
     {KEY, "I", P_MAGENTA, HID_KEY_3, 0},
     {KEY, "D", P_BLUE, HID_KEY_4, 0},
     {KEY, "SP", P_WHITE, HID_KEY_SPACE, 0},
     {KEY, "cZ", P_GRAY4, HID_KEY_Z, KEYBOARD_MODIFIER_LEFTCTRL}},
    {{"Zm", P_RED, HID_KEY_A, HID_KEY_B, 0, 0, KEY, HID_KEY_G, 0},
     {"Rt", P_GREEN, HID_KEY_C, HID_KEY_D, 0, 0, KEY, HID_KEY_H, 0},
     {"BrS", P_BLUE, HID_KEY_E, HID_KEY_F, 0, 0, KEY, HID_KEY_I, 0}},
    0};
static CompleteProfile photoshopProfile = {
    "Photoshop",
    P_BLUE,
    P_WHITE,
    {{KEY, "Esc", P_RED, HID_KEY_ESCAPE, 0},
     {KEY, "Nxt", P_GREEN, HID_KEY_N, 0},
     {KEY, "fil", P_YELLOW, HID_KEY_R, 0},
     {KEY, "Del", P_SKYBLUE, HID_KEY_S, 0},
     {KEY, "Ctrl", P_ORANGE, 0, KEYBOARD_MODIFIER_LEFTCTRL},
     {KEY, "Shft", P_ORANGE, 0, KEYBOARD_MODIFIER_LEFTSHIFT},
     {KEY, "Alt", P_ORANGE, 0, KEYBOARD_MODIFIER_LEFTALT},
     {MOUSE_RIGHT_CLICK, "M-R", P_ORANGE, 0, 0},
     {KEY, "Br", P_RED, HID_KEY_B, 0},
     {KEY, "Pn", P_GREEN, HID_KEY_C, 0},
     {KEY, "S", P_YELLOW, HID_KEY_1, 0},
     {KEY, "V", P_SKYBLUE, HID_KEY_2, 0},
     {KEY, "I", P_MAGENTA, HID_KEY_3, 0},
     {KEY, "D", P_BLUE, HID_KEY_4, 0},
     {KEY, "SP", P_WHITE, HID_KEY_SPACE, 0},
     {KEY, "cZ", P_GRAY4, HID_KEY_Z, KEYBOARD_MODIFIER_LEFTCTRL}},
    {{"Zm", P_RED, HID_KEY_A, HID_KEY_B, 0, 0, KEY, HID_KEY_G, 0},
     {"Rt", P_GREEN, HID_KEY_C, HID_KEY_D, 0, 0, KEY, HID_KEY_H, 0},
     {"BrS", P_BLUE, HID_KEY_E, HID_KEY_F, 0, 0, KEY, HID_KEY_I, 0}},
    0};
static CompleteProfile fireAlpacaProfile = {
    "FireAlpaca",
    P_ORANGE,
    P_BLACK,
    {{KEY, "Esc", P_RED, HID_KEY_ESCAPE, 0},
     {KEY, "Nxt", P_GREEN, HID_KEY_N, 0},
     {KEY, "fil", P_YELLOW, HID_KEY_R, 0},
     {KEY, "Del", P_SKYBLUE, HID_KEY_S, 0},
     {KEY, "Ctrl", P_ORANGE, 0, KEYBOARD_MODIFIER_LEFTCTRL},
     {KEY, "Shft", P_ORANGE, 0, KEYBOARD_MODIFIER_LEFTSHIFT},
     {KEY, "Alt", P_ORANGE, 0, KEYBOARD_MODIFIER_LEFTALT},
     {MOUSE_RIGHT_CLICK, "M-R", P_ORANGE, 0, 0},
     {KEY, "Br", P_RED, HID_KEY_B, 0},
     {KEY, "Pn", P_GREEN, HID_KEY_C, 0},
     {KEY, "S", P_YELLOW, HID_KEY_1, 0},
     {KEY, "V", P_SKYBLUE, HID_KEY_2, 0},
     {KEY, "I", P_MAGENTA, HID_KEY_3, 0},
     {KEY, "D", P_BLUE, HID_KEY_4, 0},
     {KEY, "SP", P_WHITE, HID_KEY_SPACE, 0},
     {KEY, "cZ", P_GRAY4, HID_KEY_Z, KEYBOARD_MODIFIER_LEFTCTRL}},
    {{"Zm", P_RED, HID_KEY_A, HID_KEY_B, 0, 0, KEY, HID_KEY_G, 0},
     {"Rt", P_GREEN, HID_KEY_C, HID_KEY_D, 0, 0, KEY, HID_KEY_H, 0},
     {"BrS", P_BLUE, HID_KEY_E, HID_KEY_F, 0, 0, KEY, HID_KEY_I, 0}},
    0};

static CompleteProfile GIMPProfile = {
    "GIMP",
    P_GREEN,
    P_WHITE,
    {{KEY, "Esc", P_RED, HID_KEY_ESCAPE, 0},
     {KEY, "Nxt", P_GREEN, HID_KEY_N, 0},
     {KEY, "fil", P_YELLOW, HID_KEY_R, 0},
     {KEY, "Del", P_SKYBLUE, HID_KEY_S, 0},
     {KEY, "Ctrl", P_ORANGE, 0, KEYBOARD_MODIFIER_LEFTCTRL},
     {KEY, "Shft", P_ORANGE, 0, KEYBOARD_MODIFIER_LEFTSHIFT},
     {KEY, "Alt", P_ORANGE, 0, KEYBOARD_MODIFIER_LEFTALT},
     {MOUSE_RIGHT_CLICK, "M-R", P_ORANGE, 0, 0},
     {KEY, "Br", P_RED, HID_KEY_B, 0},
     {KEY, "Pn", P_GREEN, HID_KEY_C, 0},
     {KEY, "S", P_YELLOW, HID_KEY_1, 0},
     {KEY, "V", P_SKYBLUE, HID_KEY_2, 0},
     {KEY, "I", P_MAGENTA, HID_KEY_3, 0},
     {KEY, "D", P_BLUE, HID_KEY_4, 0},
     {KEY, "SP", P_WHITE, HID_KEY_SPACE, 0},
     {KEY, "cZ", P_GRAY4, HID_KEY_Z, KEYBOARD_MODIFIER_LEFTCTRL}},
    {{"Zm", P_RED, HID_KEY_A, HID_KEY_B, 0, 0, KEY, HID_KEY_G, 0},
     {"Rt", P_GREEN, HID_KEY_C, HID_KEY_D, 0, 0, KEY, HID_KEY_H, 0},
     {"BrS", P_BLUE, HID_KEY_E, HID_KEY_F, 0, 0, KEY, HID_KEY_I, 0}},
    0};
static CompleteProfile InkscapeProfile = {
    "Inkscape",
    P_GREEN,
    P_WHITE,
    {{KEY, "Esc", P_RED, HID_KEY_ESCAPE, 0},
     {KEY, "Nxt", P_GREEN, HID_KEY_N, 0},
     {KEY, "fil", P_YELLOW, HID_KEY_R, 0},
     {KEY, "Del", P_SKYBLUE, HID_KEY_S, 0},
     {KEY, "Ctrl", P_ORANGE, 0, KEYBOARD_MODIFIER_LEFTCTRL},
     {KEY, "Shft", P_ORANGE, 0, KEYBOARD_MODIFIER_LEFTSHIFT},
     {KEY, "Alt", P_ORANGE, 0, KEYBOARD_MODIFIER_LEFTALT},
     {MOUSE_RIGHT_CLICK, "M-R", P_ORANGE, 0, 0},
     {KEY, "Br", P_RED, HID_KEY_B, 0},
     {KEY, "Pn", P_GREEN, HID_KEY_C, 0},
     {KEY, "S", P_YELLOW, HID_KEY_1, 0},
     {KEY, "V", P_SKYBLUE, HID_KEY_2, 0},
     {KEY, "I", P_MAGENTA, HID_KEY_3, 0},
     {KEY, "D", P_BLUE, HID_KEY_4, 0},
     {KEY, "SP", P_WHITE, HID_KEY_SPACE, 0},
     {KEY, "cZ", P_GRAY4, HID_KEY_Z, KEYBOARD_MODIFIER_LEFTCTRL}},
    {{"Zm", P_RED, HID_KEY_A, HID_KEY_B, 0, 0, KEY, HID_KEY_G, 0},
     {"Rt", P_GREEN, HID_KEY_C, HID_KEY_D, 0, 0, KEY, HID_KEY_H, 0},
     {"BrS", P_BLUE, HID_KEY_E, HID_KEY_F, 0, 0, KEY, HID_KEY_I, 0}},
    0};
static CompleteProfile dummyProfile = {
    "Dummy",
    P_BLUE,
    P_WHITE,
    {{NONE_KEY, "", P_WHITE, 0, 0},
     {NONE_KEY, "", P_WHITE, 0, 0},
     {NONE_KEY, "", P_WHITE, 0, 0},
     {NONE_KEY, "", P_WHITE, 0, 0},
     {NONE_KEY, "", P_WHITE, 0, 0},
     {NONE_KEY, "", P_WHITE, 0, 0},
     {NONE_KEY, "", P_WHITE, 0, 0},
     {NONE_KEY, "", P_WHITE, 0, 0},
     {NONE_KEY, "", P_WHITE, 0, 0},
     {NONE_KEY, "", P_WHITE, 0, 0},
     {NONE_KEY, "", P_WHITE, 0, 0},
     {NONE_KEY, "", P_WHITE, 0, 0},
     {NONE_KEY, "", P_WHITE, 0, 0},
     {NONE_KEY, "", P_WHITE, 0, 0},
     {NONE_KEY, "", P_WHITE, 0, 0},
     {NONE_KEY, "", P_WHITE, 0, 0}},
    {{"", P_WHITE, 0, 0, 0, 0, NONE_KEY, 0, 0},
     {"", P_WHITE, 0, 0, 0, 0, NONE_KEY, 0, 0},
     {"", P_WHITE, 0, 0, 0, 0, NONE_KEY, 0, 0}},
    0};
CompleteProfile ProfileManager::profiles[] = {
    // photoshopProfile,
    explorerProfile,
    fireAlpacaProfile,
    GIMPProfile,
    InkscapeProfile,
    dummyProfile,
    dummyProfile,
    dummyProfile,
    dummyProfile,
    dummyProfile,
    dummyProfile,
    dummyProfile,
};

const int ProfileManager::profileCountMax = sizeof(ProfileManager::profiles) / sizeof(ProfileManager::profiles[0]);
int ProfileManager::profileCount = 4;

int ProfileManager::currentProfileIndex = 0;

// --- プロファイル管理関数 ---
void ProfileManager::initDefaultProfiles() {
    /*
        if (loadProfilesFromFile(profileFileName))
        {
            currentProfileIndex = 0;
            Serial.println("Default profiles initialized successfully");
        }
        else
        {
            saveProfilesToFile(initJson);
            Serial.println("Failed to initialize default profiles");
        }
            */
};
void ProfileManager::saveProfiles()
{
    if (saveProfilesToFile(profileFileName))
    {
        Serial.println("Profiles saved successfully");
    }
    else
    {
        Serial.println("Failed to save profiles");
    }
};

void ProfileManager::loadProfiles()
{
    if (loadProfilesFromFile(profileFileName))
    {
        Serial.println("Profiles loaded successfully");
    }
    else
    {
        saveProfilesToFile(profileFileName);

        Serial.println("Failed to load profiles");
    }
};
int ProfileManager::indexOfProfile(const char *name)
{
    for (int i = 0; i < profileCount; i++)
    {
        if (strcmp(profiles[i].caption.c_str(), name) == 0)
        {
            return i;
        }
    }
    return -1;
}
bool ProfileManager::saveActiveProfileName()
{
    bool ret = false;

    if ((currentProfileIndex >= 0) && (currentProfileIndex < profileCount))
    {
        String nm = getCurrentProfile().caption;
        ret = FileUtils::saveText(ActiveProfileFileName, nm);
        Serial.println("JSON saved to LittleFS");
    }
    return ret;
}

bool ProfileManager::setActiveProfile(int index)
{
    if (index < 0 || index >= profileCount)
    {
        Serial.println("Invalid profile index");
        return false;
    }
    currentProfileIndex = index % profileCount;

    saveActiveProfileName();
    return true;
}
bool ProfileManager::setActiveProfile(const char *name)
{
    return setActiveProfile(indexOfProfile(name));
}
bool ProfileManager::setActiveProfile(String name)
{
    return setActiveProfile(indexOfProfile(name.c_str()));
}
void ProfileManager::switchToNextProfile()
{
    setActiveProfile((currentProfileIndex + 1) % profileCount);
    saveActiveProfileName();
}

void ProfileManager::switchToPrevProfile()
{
    setActiveProfile((currentProfileIndex - 1 + profileCount) % profileCount);
    saveActiveProfileName();
}
CompleteProfile &ProfileManager::getCurrentProfile()
{
    return profiles[currentProfileIndex];
}
CompleteProfile *ProfileManager::getCurrentProfilePtr()
{
    return &profiles[currentProfileIndex];
}

// --- JSON処理関数 ---
JsonDocument ProfileManager::profileToJson(const CompleteProfile &profile)
{
    JsonDocument doc;

    doc["caption"] = profile.caption;
    // キー設定をJSONに変換
    doc["barPalNum"] = profile.barPalNum;
    doc["paletteNum"] = profile.paletteNum;
    JsonArray keys = doc["keys"].to<JsonArray>();
    for (int i = 0; i < KEY_MATRIX_SIZE; i++)
    {
        JsonObject keyObj;
        keyObj["cap"] = profile.keys[i].caption;
        JsonArray keysnum = keyObj["keys"].to<JsonArray>();
        keysnum.add(profile.keys[i].function);
        keysnum.add(profile.keys[i].primaryKey);
        keysnum.add(profile.keys[i].modifiers);
        keysnum.add(profile.keys[i].paletteNum);
    }

    // ロータリーエンコーダー設定をJSONに変換
    JsonArray rotaries = doc["rotaries"].to<JsonArray>();
    for (int i = 0; i < ROTARY_COUNT; i++)
    {
        JsonObject keyObj;
        keyObj["cap"] = profile.rotaries[i].caption;

        JsonArray keysnum = keyObj["rots"].to<JsonArray>();
        keysnum.add(profile.rotaries[i].clockwiseKey);
        keysnum.add(profile.rotaries[i].counterClockwiseKey);
        keysnum.add(profile.rotaries[i].clockwiseModifier);
        keysnum.add(profile.rotaries[i].counterClockwiseModifier);
        keysnum.add(profile.rotaries[i].function);
        keysnum.add(profile.rotaries[i].primaryKey);
        keysnum.add(profile.rotaries[i].modifiers);
        keysnum.add(profile.rotaries[i].modifiers);
        keysnum.add(profile.rotaries[i].paletteNum);
    }

    return doc;
}

String ProfileManager::profileToJsonString(const CompleteProfile &profile)
{
    JsonDocument doc = profileToJson(profile);
    String jsonString;
    serializeJson(doc, jsonString);
    return jsonString;
}

bool ProfileManager::jsonToProfile(const JsonDocument &doc, CompleteProfile &profile)
{

    return false;
    profile.caption = doc["caption"].as<const char *>();
    profile.barPalNum = doc["barPalNum"].as<uint8_t>();
    profile.paletteNum = doc["paletteNum"].as<uint8_t>();

    // キー設定を復元

    JsonArrayConst keys = doc["keys"].as<JsonArrayConst>();
    if (keys.size() != KEY_MATRIX_SIZE)
        return false;

    for (int i = 0; i < KEY_MATRIX_SIZE; i++)
    {
        JsonObjectConst jo = keys[i].as<JsonObjectConst>();

        profile.keys[i].caption = jo["cap"].as<const char *>();
        JsonArrayConst ja = jo["keys"].as<JsonArrayConst>();
        if (ja.size() < 3)
            return false;
        profile.keys[i].function = (KeyFunction)ja[0].as<int>();
        profile.keys[i].primaryKey = ja[1].as<uint8_t>();
        profile.keys[i].modifiers = ja[2].as<uint8_t>();
        profile.keys[i].paletteNum = ja[3].as<uint8_t>();
    }

    // ロータリーエンコーダー設定を復元
    JsonArrayConst rotaries = doc["rotaries"].as<JsonArrayConst>();
    for (int i = 0; i < ROTARY_COUNT; i++)
    {
        JsonObjectConst jo = rotaries[i].as<JsonObjectConst>();

        profile.rotaries[i].caption = jo["cap"].as<const char *>();
        JsonArrayConst ja = jo["rots"].as<JsonArrayConst>();

        if (ja.size() >= 7)
        {
            profile.rotaries[i].clockwiseKey = ja[0].as<uint8_t>();
            profile.rotaries[i].clockwiseModifier = ja[1].as<uint8_t>();
            profile.rotaries[i].counterClockwiseKey = ja[2].as<uint8_t>();
            profile.rotaries[i].counterClockwiseModifier = ja[3].as<uint8_t>();
            profile.rotaries[i].function = (KeyFunction)ja[4].as<int>();
            profile.rotaries[i].primaryKey = ja[5].as<uint8_t>();
            profile.rotaries[i].modifiers = ja[6].as<uint8_t>();
            profile.rotaries[i].paletteNum = ja[7].as<uint8_t>();
        }
        else
        {
            return false;
        }
    }
    profile.SelectedRotaryIndex = 0;

    return true;
}

JsonDocument ProfileManager::allProfilesToJson()
{
    JsonDocument doc;
    JsonArray profilesArray = doc["profiles"].to<JsonArray>();

    for (int i = 0; i < profileCount; i++)
    {
        profilesArray.add(profileToJson(profiles[i]));
    }

    return doc;
    // String jsonString;
    // serializeJson(doc, jsonString);
    // return jsonString;
}
String ProfileManager::allProfilesToJsonString()
{
    String jsonString;
    serializeJson(allProfilesToJson(), jsonString);
    return jsonString;
}
bool ProfileManager::jsonToAllProfiles(const String &jsonString)
{
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, jsonString);

    if (error)
    {
        return false;
    }

    JsonArray profilesArray = doc["profiles"];
    int loadedCount = 0;

    std::vector<CompleteProfile> list;
    for (JsonObject profileObj : profilesArray)
    {
        CompleteProfile pf;
        if (jsonToProfile(profileObj, pf))
        {
            list.push_back(pf);
        }
    }
    int sz = list.size();
    if (sz < 0)
    {
        return false;
    }
    if (sz > profileCountMax)
    {
        sz = profileCountMax;
    }
    profileCount = sz;
    // Load the profiles into the main array
    for (size_t i = 0; i < sz; i++)
    {
        profiles[i] = list[i];
    }

    return true;
}

bool ProfileManager::saveProfilesToFile(const String &filename)
{
    bool ret = false;
    String jsonString = allProfilesToJsonString();

    if (FileUtils::saveText(filename, jsonString))
    {
        Serial.println("Profiles saved successfully");
        ret = true;
    }
    else
    {
        Serial.println("Failed to save profiles");
    }
    return ret;
}

bool ProfileManager::loadProfilesFromFile(const String &filename)
{
    bool ret = false;
    if (!FileUtils::exists(filename))
    {
        Serial.println("Profile file does not exist");
        return ret;
    }
    String buffer = "";
    buffer = FileUtils::loadText(filename);
    if (buffer.length() > 0)
    {
        ret = jsonToAllProfiles(buffer);
    }
    else
    {
        Serial.println("Failed to open profile file for reading");
    }
    return ret;
}
void ProfileManager::saveDefaultProfiles()
{
    // saveFile(profileFileName, initJson);
}
void ProfileManager::checkDefaultProfiles()
{
    if (!FileUtils::exists(profileFileName))
    {
        Serial.println("Profile file does not exist");
        saveDefaultProfiles();
    }
}
void ProfileManager::setRotarySelectIndex(int index)
{
    if (index >= 0 && index < ROTARY_COUNT)
    {
        RotaryConfig &rc = profiles[currentProfileIndex].rotaries[index];
        if ((rc.clockwiseKey == 0) && (rc.clockwiseModifier == 0) && (rc.counterClockwiseKey == 0) && (rc.counterClockwiseModifier == 0) && (rc.function == NONE_KEY) && (rc.primaryKey == 0) && (rc.modifiers == 0))
            return;
        profiles[currentProfileIndex].SelectedRotaryIndex = index;
    }
}
