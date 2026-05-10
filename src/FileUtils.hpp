#pragma once
#ifndef FILE_UTIL_HPP
#define FILE_UTIL_HPP

#include <Arduino.h>
#include <LittleFS.h>

class FileUtils
{
private:
	static bool _initialized;

public:
	FileUtils()
	{
		_initialized = false;
	}
	static bool begin();
	static bool saveText(const String &fileName, const String &text);
	static String loadText(const String &fileName);
	static bool exists(const String &fileName);
};

#endif // FILE_UTIL_HPP