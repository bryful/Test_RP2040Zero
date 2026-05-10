
#include <Arduino.h>
#include <Adafruit_TinyUSB.h>
#include <ArduinoJson.h>
#include <LittleFS.h>
#include <RotaryEncoder.h>
#include "LGFX_SPI_ST7789.hpp"
#include "keypad_common.hpp"
#include "keypad_matrix.hpp"
#include "spi_display.hpp"
#include "SerialUtil.hpp"
#include "FileUtils.hpp"
#include "profile_manager.hpp"

#define USER_BUTTON_PIN 29

// キーボード用HIDインスタンス
Adafruit_USBD_HID usb_hid_keyboard;
// マウス用HIDインスタンス
Adafruit_USBD_HID usb_hid_mouse;

// キーボード記述子
uint8_t const desc_hid_report_keyboard[] = {
    TUD_HID_REPORT_DESC_KEYBOARD()};
// マウス記述子
uint8_t const desc_hid_report_mouse[] = {
    TUD_HID_REPORT_DESC_MOUSE()};

LGFX_SPI_ST7789 lcd;
SerialUtil su;
FileUtils fu;
// キーマトリックス設定
// ロータリーエンコーダーピン定義
// #define ROTARY_CLK 3
// #define ROTARY_DT 4
// #define ROTARY_SW 2
// #define ROTARY_MODE_SW0 7
// #define ROTARY_MODE_SW1 6
// #define ROTARY_MODE_SW2 5

#define ROTARY_CLK 1
#define ROTARY_DT 2
#define ROTARY_SW 0
// s1 s2 s3 clk dt sw 5v gnd うえから
// gnd 5v sw dt clk r3 r2 r1 正面
// r1 r2 r3 r4 c1 c2 c3 c4 うえから
// c4 c3 c2 c1 r4 r3 r2 r1 正面
#define ROTARY_MODE_SW0 5
#define ROTARY_MODE_SW1 4
#define ROTARY_MODE_SW2 3

// キーマトリックス設定
const int ROWS = 4;
const int COLS = 4;
const int rowPins[4] = {29, 28, 27, 26};
const int colPins[4] = {15, 14, 13, 12};
bool keyPressed[KEY_MATRIX_SIZE] = {false};

RotaryEncoder encoder(ROTARY_CLK, ROTARY_DT, RotaryEncoder::LatchMode::TWO03);

// display
/*
rtry_sw 2
rtry_clk 1
rtry_dt 0

rtry_sw0 5
rtry_sw1 4
rtry_sw2 3

gnd gnd
vcc 3.3v
scl 6 (SCLK)
sda 7 (MOSI
rst 8
dc 9
cs 10 CS
bl 11


row0 29
row1 28
row2 27
row3 26
col0 15
col1 14
col2 13
col3 12


14-22

*/

String msg;
void setup()
{
  Serial.begin(115200);
  pinMode(ROTARY_MODE_SW0, INPUT_PULLUP);
  pinMode(ROTARY_MODE_SW1, INPUT_PULLUP);
  pinMode(ROTARY_MODE_SW2, INPUT_PULLUP);
  pinMode(ROTARY_SW, INPUT_PULLUP);

  //  マウスHID初期化
  usb_hid_mouse.setReportDescriptor(desc_hid_report_mouse, sizeof(desc_hid_report_mouse));
  usb_hid_mouse.setStringDescriptor("TinyUSB Mouse");
  usb_hid_mouse.begin();

  // キーボードHID初期化
  usb_hid_keyboard.setReportDescriptor(desc_hid_report_keyboard, sizeof(desc_hid_report_keyboard));
  usb_hid_keyboard.setStringDescriptor("TinyUSB Keyboard");
  usb_hid_keyboard.begin();

  delay(1000); // USB初期化待ち

  keypadMatrixInit();

  FileUtils::begin();
  spi_display::init(&lcd);
  // lcd_display::drawDisplay(0, keyPressed, ProfileManager::profiles, ProfileManager::profileCount, ProfileManager::currentProfileIndex);
  spi_display::drawDisp(keyPressed, ProfileManager::getCurrentProfilePtr());
}

bool RTRY(CompleteProfile *profile)
{
  bool showFlag = false;
  encoder.tick();
  static bool RSW0_p = HIGH;
  static bool RSW1_p = HIGH;
  static bool RSW2_p = HIGH;
  static bool R_SW_p = HIGH;
  bool RSW0 = digitalRead(ROTARY_MODE_SW0);
  bool RSW1 = digitalRead(ROTARY_MODE_SW1);
  bool RSW2 = digitalRead(ROTARY_MODE_SW2);
  if (RSW0_p == HIGH && RSW0 == LOW)
  {
    ProfileManager::setRotarySelectIndex(0);
    Serial.println("Rotary Switch 0 activated");
    showFlag = true;
    spi_display::drawDisp(ProfileManager::getCurrentProfilePtr());
    while (digitalRead(ROTARY_MODE_SW0) == LOW)
    {
      delay(100);
    }
  }
  RSW0_p = RSW0;
  if (RSW1_p == HIGH && RSW1 == LOW)
  {
    ProfileManager::setRotarySelectIndex(1);
    Serial.println("Rotary Switch 1 activated");
    showFlag = true;
    spi_display::drawDisp(ProfileManager::getCurrentProfilePtr());
    while (digitalRead(ROTARY_MODE_SW1) == LOW)
    {
      delay(100);
    }
  }
  RSW1_p = RSW1;
  if (RSW2_p == HIGH && RSW2 == LOW)
  {
    profile->SelectedRotaryIndex = 2;
    ProfileManager::setRotarySelectIndex(2);
    showFlag = true;
    spi_display::drawDisp(ProfileManager::getCurrentProfilePtr());
    while (digitalRead(ROTARY_MODE_SW2) == LOW)
    {
      delay(100);
    }
  }
  RSW2_p = RSW2;

  RotaryEncoder::Direction dir = encoder.getDirection();
  uint8_t keycode[6] = {0, 0, 0, 0, 0, 0};
  uint8_t modkey = 0;
  RotaryConfig rt = profile->rotaries[profile->SelectedRotaryIndex];

  bool R_SW = digitalRead(ROTARY_SW);
  if (R_SW_p == HIGH && R_SW == LOW)
  {
    Serial.println("Rotary Switch pushed");
    keycode[0] = rt.primaryKey;
    modkey |= rt.modifiers;
    usb_hid_keyboard.keyboardReport(0, modkey, keycode);
    delay(100);
    usb_hid_keyboard.keyboardRelease(0);
    while (digitalRead(ROTARY_SW) == LOW)
    {
      delay(100);
    }
    return false;
  }
  R_SW_p = R_SW;

  if (dir == RotaryEncoder::Direction::CLOCKWISE)
  {
    Serial.println("右回り");
    keycode[0] = rt.clockwiseKey;
    modkey |= rt.clockwiseModifier;
  }
  else if (dir == RotaryEncoder::Direction::COUNTERCLOCKWISE)
  {
    Serial.println("左回り");
    keycode[0] = rt.counterClockwiseKey;
    modkey |= rt.counterClockwiseModifier;
  }
  if (keycode[0] != 0)
  {
    usb_hid_keyboard.keyboardReport(0, modkey, keycode);
    delay(100);
    usb_hid_keyboard.keyboardRelease(0);
  }

  return showFlag;
}
void loop()
{
  static int prevKeyCode = 0;
  static bool mousePressed = false;
  bool showFlag = false;
  CompleteProfile *profile = ProfileManager::getCurrentProfilePtr();

  TinyUSBDevice.task();
  su.handleSerial();

  showFlag |= RTRY(profile);

  // キーマトリックススキャン
  int keyCode = scanMatrixDebounced();
  if (keyCode != prevKeyCode)
  {
    if (keyCode == 0)
    {
      for (int i = 0; i < KEY_MATRIX_SIZE; i++)
      {
        keyPressed[i] = false;
      }
      usb_hid_keyboard.keyboardRelease(0);
      usb_hid_mouse.mouseReport(0, 0, 0, 0, 0, 0);
      mousePressed = false;
    }
    else
    {
      uint8_t keycode[6] = {0, 0, 0, 0, 0, 0};
      uint8_t modkey = 0;
      uint8_t mous = 0;
      bool mr = false;
      bool ml = false;
      int keyidx = 0;
      for (int i = 0; i < KEY_MATRIX_SIZE; i++)
      {
        keyPressed[i] = (keyCode & (1 << i)) != 0;
        if (keyPressed[i] && profile->keys[i].function != KeyFunction::NONE_KEY)
        {
          if (profile->keys[i].function == KeyFunction::MOUSE_RIGHT_CLICK)
          {
            mous |= MOUSE_BUTTON_RIGHT;
          }
          else if (profile->keys[i].function == KeyFunction::MOUSE_LEFT_CLICK)
          {
            mous |= MOUSE_BUTTON_LEFT;
          }
          else if (profile->keys[i].function == KeyFunction::MOUSE_MID_CLICK)
          {
            mous |= MOUSE_BUTTON_MIDDLE;
          }
          else
          {
            keycode[keyidx++] = profile->keys[i].primaryKey;
            modkey |= profile->keys[i].modifiers;
            if (keyidx >= 6)
              break;
          }
        }
      }
      if (mousePressed == false && (mous > 0))
      {

        usb_hid_mouse.mouseReport(0, mous, 0, 0, 0, 0);
        mousePressed = true;
      }
      else if (mousePressed == true && (mous == 0))
      {
        usb_hid_mouse.mouseReport(0, 0, 0, 0, 0, 0);
        mousePressed = false;
      }
      usb_hid_keyboard.keyboardReport(0, modkey, keycode);
      Serial.printf("ModKey: %d\n", modkey);
      Serial.printf("KeyCode: %d,%d,%d,%d,%d,%d\n", keycode[0], keycode[1], keycode[2], keycode[3], keycode[4], keycode[5]);
    }
    showFlag = true;
    prevKeyCode = keyCode;
  }
  if (showFlag)
  {
    spi_display::drawDisp(keyPressed, ProfileManager::getCurrentProfilePtr());
  }
}