#pragma once
#ifndef PROFILE_MANAGER_HPP
#define PROFILE_MANAGER_HPP
// #define DISABLE_FS_H_WARNING // この行を追加

#include <Arduino.h>
#include <Adafruit_TinyUSB.h>
#include <ArduinoJson.h>
#include <LittleFS.h> // ESP32 LittleFSライブラリ
#include "keypad_common.hpp"
#include "FileUtils.hpp"
// #include "LGFX_ESP32S3WROOM1N8R2_SPI_ST7789.hpp"
#include "FileUtils.hpp"
#include "spi_display.hpp"

static String ActiveProfileFileName = "/pref.json";
// プロファイル管理クラス
class ProfileManager
{
public:
    static const int MAX_PROFILES = 20;
    // プロファイル定義
    static CompleteProfile profiles[];
    static const int profileCountMax;
    static int profileCount;
    static int currentProfileIndex;

    // 初期化・管理関数
    static void initDefaultProfiles();
    static void saveProfiles();
    static void loadProfiles();

    static int indexOfProfile(const char *name);
    static bool setActiveProfile(int index);
    static bool setActiveProfile(const char *name);
    static bool setActiveProfile(String name);
    static void switchToNextProfile();
    static void switchToPrevProfile();
    static CompleteProfile &getCurrentProfile();
    static CompleteProfile *getCurrentProfilePtr();

    static void setRotarySelectIndex(int index);
    static bool saveActiveProfileName();
    // JSON処理関数
    static JsonDocument profileToJson(const CompleteProfile &profile);
    static String profileToJsonString(const CompleteProfile &profile);

    static bool jsonToProfile(const JsonDocument &doc, CompleteProfile &profile);

    static JsonDocument allProfilesToJson();
    static String allProfilesToJsonString();
    static bool jsonToAllProfiles(const String &jsonString);

    // LittleFS読み書き関数
    static bool saveProfilesToFile(const String &filename);
    static bool loadProfilesFromFile(const String &filename);

    static void saveDefaultProfiles();
    static void checkDefaultProfiles();
};

#endif // PROFILE_MANAGER_HPP
