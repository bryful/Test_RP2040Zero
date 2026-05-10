#pragma once
#ifndef SPI_DISPLAY_HPP
#define SPI_DISPLAY_HPP
#include <Arduino.h>
#include <ArduinoJson.h>
#include "LGFX_SPI_ST7789.hpp"
#include "keypad_common.hpp"
#include "LittleFS.h"

enum paletteNumber
{
	P_BLACK,
	P_GRAY1,
	P_GRAY2,
	P_GRAY3,
	P_GRAY4,
	P_WHITE,
	P_RED,
	P_DARKRED,
	P_GREEN,
	P_DARKGREEN,
	P_BLUE,
	P_SKYBLUE,
	P_DARKBLUE,
	P_MAGENTA,
	P_YELLOW,
	P_ORANGE
};

class spi_display
{
public:
	struct DisplayState
	{
		bool keyPressed[KEY_MATRIX_SIZE];
		// bool rotaryPressed[ROTARY_COUNT];
		// bool profileActive[10]; // プロファイル数に応じて調整
		// int selectedProfileIndex;
		// bool activeKeyDisplayed; // アクティブキー表示の状態
		// String lastActiveKeys;	 // 前回表示したアクティブキー文字列
	};
	static LGFX_Sprite *iconWaku;
	static LGFX_Sprite *iconPush;
	static LGFX_Sprite *iconRotary;
	static LGFX_Sprite *iconRotaryActive;

private:
	static DisplayState displayState;

	static LGFX_SPI_ST7789 *display;

	static LGFX_Sprite *sprite;

	static void drawIcon(int x, int y, bool keyPressed, String caption, uint8_t paletteNum);
	static void drawRIcon(int index, bool keyPressed, String caption, uint8_t paletteNum);

	static uint16_t ForeColor;
	static uint16_t BackColor;

public:
	// 初期化関数
	static void init(LGFX_SPI_ST7789 *lcd);
	static void setPalette(int index, uint16_t color);
	static void drawDisp(bool *keyPressed, CompleteProfile *profile);
	static void drawDisp(CompleteProfile *profile);
};

#endif