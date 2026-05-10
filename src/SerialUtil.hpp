#pragma once
#ifndef SERIAL_UTIL_HPP
#define SERIAL_UTIL_HPP

#include <Arduino.h>
#include <ArduinoJson.h>
#include "LittleFS.h"
#include "pico/unique_id.h"
#include "pico/stdlib.h"
#include "hardware/structs/rosc.h"
#include "profile_manager.hpp"
#include "spi_display.hpp"

class SerialUtil
{
private:
public:
	String readText = "";
	JsonDocument jsonDoc;

	String GetSerialReadAll();
	bool GetJsonData(String text);
	bool handleSerial();
};

#endif // SERIAL_UTIL_HPP