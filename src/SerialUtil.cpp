#include "SerialUtil.hpp"
String SerialUtil::GetSerialReadAll()
{
	readText = "";
	jsonDoc.clear();
	std::vector<byte> buffer;
	if (Serial.available() <= 0)
		return "";

	const int MAX_BYTES = 2048;
	int byteCount = 0;

	while (byteCount < MAX_BYTES)
	{
		if (Serial.available())
		{
			int byteRead = Serial.read();
			if (byteRead >= 0)
			{
				buffer.push_back(byteRead);
				byteCount++;
			}
		}
		else
		{
			break;
		}
	}

	if (byteCount > 0)
	{
		buffer.push_back(0); // null terminator
		readText = String((char *)buffer.data());
		readText.trim(); // 余分な空白を削除
	}

	return readText;
}
bool SerialUtil::GetJsonData(String text)
{
	jsonDoc.clear();
	bool ret = true;

	if (text.length() > 0)
	{
		int startIdx = text.indexOf("{");
		int endIdx = text.lastIndexOf("}");

		if ((startIdx >= 0) && (startIdx < endIdx))
		{
			String jsonText = text.substring(startIdx, endIdx + 1);
			DeserializationError error = deserializeJson(jsonDoc, jsonText);
			ret = (error == DeserializationError::Ok);
		}
		else
		{
			ret = false;
		}
	}

	return ret;
}
extern "C" char *sbrk(int i);

int freeMemory()
{
	char stack_dummy;
	return &stack_dummy - sbrk(0);
}
bool SerialUtil::handleSerial()
{
	bool ret = false;
	GetSerialReadAll();
	if (readText == "")
	{
		return ret;
	}

	if (GetJsonData(readText))
	{
		if (!jsonDoc["cmd"].isNull())
		{
			String cmd = jsonDoc["cmd"];
			if (cmd == "freeMemory")
			{
				Serial.println("Free RAM: " + String(freeMemory() / 1024));
				ret = true;
			}
			else if (jsonDoc["info"].isNull())
			{
				Serial.print("ARDUINO_ARCH_RP2040:"); // 例: "pico"
				Serial.println(ARDUINO_ARCH_RP2040);  // 例: "pico"
				Serial.print("ARDUINO_VARIANT:");	  // バリアント名
				Serial.println(ARDUINO_VARIANT);
				Serial.print("PICO_FLASH_SIZE:");
				Serial.println(String(PICO_FLASH_SIZE_BYTES / (1024 * 1024)) + "MB");
				Serial.println("Free RAM: " + String(freeMemory() / 1024) + "KB");
				Serial.print("BOARD_NAME:");
				Serial.println(BOARD_NAME);

				pico_unique_board_id_t id;
				pico_get_unique_board_id(&id);
				Serial.print("Unique ID: ");
				for (int i = 0; i < PICO_UNIQUE_BOARD_ID_SIZE_BYTES; i++)
				{
					Serial.printf("%02X", id.id[i]);
				}
				Serial.println();
				Serial.printf("ROM version: %d\n", rp2040_rom_version());
				ret = true;
			}
		}
		else if (!jsonDoc["profile"].isNull())
		{
			String profileName = jsonDoc["profile"].as<String>();
			if (ProfileManager::setActiveProfile(profileName))
			{
				spi_display::drawDisp(ProfileManager::getCurrentProfilePtr());
				Serial.printf("Profile changed successfully. %d\n", ProfileManager::currentProfileIndex);
				ret = true;
			}
			else
			{
				Serial.println("Failed to load profile from JSON.");
				ret = false;
			}
		}
		else if (!jsonDoc["index"].isNull())
		{
			int idx = jsonDoc["index"].as<int>();
			if (ProfileManager::setActiveProfile(idx))
			{

				spi_display::drawDisp(ProfileManager::getCurrentProfilePtr());
				Serial.printf("Profile changed successfully. %d\n", ProfileManager::currentProfileIndex);
				ret = true;
			}
			else
			{
				Serial.println("Failed to load profile from JSON.");
				ret = false;
			}
		}
		else if (!jsonDoc["rindex"].isNull())
		{
			int idx = jsonDoc["rindex"].as<int>();
			if (idx < 0)
				idx += 3;
			idx = idx % 3;
			CompleteProfile *profile = ProfileManager::getCurrentProfilePtr();
			if (profile != nullptr)
			{
				profile->SelectedRotaryIndex = idx;
				spi_display::drawDisp(profile);
				Serial.printf("Rotary Index changed successfully. %d\n", profile->SelectedRotaryIndex);
				ret = true;
			}
			else
			{
				Serial.println("Failed to load profile from JSON.");
				ret = false;
			}
		}
		else if (!jsonDoc["keyboard"].isNull())
		{
			String key = "{\"keyboard\":\"bry_Keyboard\"}";
			Serial.println(key);
			ret = true;
		}
	}
	else
	{
		Serial.println(readText);
		ret = true;
	}
	return ret;
}