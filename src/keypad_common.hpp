#ifndef KEYPAD_COMMON_HPP
#define KEYPAD_COMMON_HPP
#include <Arduino.h>

// キー機能の種類
enum KeyFunction
{
    NONE_KEY,
    KEY,
    MOUSE_RIGHT_CLICK, // マウス右クリック
    MOUSE_LEFT_CLICK,  // マウス左クリック
    MOUSE_MID_CLICK    // マウスミドルクリック
};

// KeyConfig構造体を先に定義
struct KeyConfig
{
    KeyFunction function;
    String caption; // キーのキャプション
    uint8_t paletteNum;
    uint8_t primaryKey;
    uint8_t modifiers;
};

// ロータリーエンコーダーの機能種類
struct RotaryConfig
{
    String caption; // ロータリーのキャプション
    uint8_t paletteNum;
    uint8_t clockwiseKey;             // 時計回り時のキー
    uint8_t counterClockwiseKey;      // 反時計回り時のキー
    uint8_t clockwiseModifier;        // 時計回り時のモディファイア
    uint8_t counterClockwiseModifier; // 反時計回り時のモディファイア
    KeyFunction function;
    uint8_t primaryKey;
    uint8_t modifiers;
};

#define KEY_MATRIX_SIZE 16
#define MAX_KEYS 12
#define ROTARY_COUNT 3

// 統合プロファイル構造体
struct CompleteProfile
{
    String caption; // プロファイル名
    uint8_t barPalNum;
    uint8_t paletteNum;
    KeyConfig keys[KEY_MATRIX_SIZE];
    RotaryConfig rotaries[ROTARY_COUNT];
    int SelectedRotaryIndex;
};
#endif