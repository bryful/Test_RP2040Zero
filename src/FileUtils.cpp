#include "FileUtils.hpp"
bool FileUtils::_initialized = false;

bool FileUtils::begin()
{
	bool ret = false;

	if (_initialized)
	{
		return true;
	}
	ret = LittleFS.begin();
	if (!ret)
	{
		LittleFS.format();
		ret = LittleFS.begin();
	}
	_initialized = ret;
	return ret;
}
bool FileUtils::saveText(const String &fileName, const String &text)
{
	if (!_initialized)
	{
		if (!begin())
		{
			return false;
		}
	}
	File file = LittleFS.open(fileName, "w");
	if (!file)
	{
		return false;
	}
	file.print(text);
	file.close();
	return true;
}
String FileUtils::loadText(const String &fileName)
{
	String content;
	if (!_initialized)
	{
		if (!begin())
		{
			return "";
		}
	}
	File file = LittleFS.open(fileName, "r");
	if (!file)
	{
		return "";
	}
	while (file.available())
	{
		content += (char)file.read();
	}
	file.close();
	return content;
}

bool FileUtils::exists(const String &fileName)
{
	if (!_initialized)
	{
		if (!begin())
		{
			return false;
		}
	}
	return LittleFS.exists(fileName);
}
