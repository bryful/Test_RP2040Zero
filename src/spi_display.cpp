#include "spi_display.hpp"

LGFX_SPI_ST7789 *spi_display::display = nullptr;
spi_display::DisplayState spi_display::displayState = {0};
LGFX_Sprite *spi_display::sprite = nullptr;

LGFX_Sprite *spi_display::iconWaku = nullptr;
LGFX_Sprite *spi_display::iconPush = nullptr;
LGFX_Sprite *spi_display::iconRotary = nullptr;
LGFX_Sprite *spi_display::iconRotaryActive = nullptr;

uint16_t spi_display::ForeColor = P_WHITE;
uint16_t spi_display::BackColor = P_BLACK;

#define COL(r, g, b) ((uint16_t)((((r) & 0b11111) << 11) | (((g) & 0b111111) << 5) | (((b) & 0b11111) << 0)))
static uint16_t colors[16] = {
	0x0,
	0x20E7,
	0x39B1,
	0x6338,
	0xCE7F,
	0xFFFF,
	0xF800,
	0xA000,
	0x7E0,
	0x400,
	0x1F,
	0x461F,
	0xFD7F,
	0xF81F,
	0xFFE0,
	0xFC00};

void spi_display::setPalette(int index, uint16_t color)
{
	if (sprite)
	{
		sprite->setPaletteColor(index, color);
	}
}

void spi_display::init(LGFX_SPI_ST7789 *lcd)
{
	if (!lcd)
	{
		Serial.println("ERROR: lcd is null!");
		return;
	}
	display = lcd;
	bool initResult = display->init();
	if (!initResult)
	{
		Serial.println("ERROR: lcd init failed!");
	}

	display->setRotation(0);
	display->setBrightness(255);
	// display->setColorDepth(16); // 16bit color depth

	sprite = new LGFX_Sprite(display);
	sprite->setColorDepth(4);
	sprite->createSprite(240, 240);

	sprite->setPaletteColor(0, TFT_BLACK);
	sprite->setFont(&lgfxJapanGothicP_16);

	for (int i = 0; i < 16; i++)
	{
		setPalette(i, colors[i]);
	}
	sprite->fillScreen(P_BLACK);
	ForeColor = P_WHITE;
	BackColor = P_BLACK;

	// LittleFS.begin();
	iconWaku = new LGFX_Sprite(sprite);
	iconWaku->setColorDepth(4);
	iconWaku->createSprite(48, 48);
	File f = LittleFS.open("/waku.bmp", "r");
	if (f)
	{
		iconWaku->drawBmp(&f, 0, 0);
		f.close();
	}

	iconPush = new LGFX_Sprite(sprite);
	iconPush->setColorDepth(4);
	iconPush->createSprite(48, 48);
	File f2 = LittleFS.open("/push.bmp", "r");
	if (f2)
	{
		iconPush->drawBmp(&f2, 0, 0);
		f2.close();
	}
	iconRotary = new LGFX_Sprite(sprite);
	iconRotary->setColorDepth(4);
	iconRotary->createSprite(40, 40);
	File f3 = LittleFS.open("/Rt0.bmp", "r");
	if (f3)
	{
		iconRotary->drawBmp(&f3, 0, 0);
		f3.close();
	}
	iconRotaryActive = new LGFX_Sprite(sprite);
	iconRotaryActive->setColorDepth(4);
	iconRotaryActive->createSprite(40, 40);
	File f4 = LittleFS.open("/Rt1.bmp", "r");
	if (f4)
	{
		iconRotaryActive->drawBmp(&f4, 0, 0);
		f4.close();
	}
}
#define ICON_W 48
#define ICON_H 48
#define TITLEBAR_H 24
#define XLEFT 4
#define YTOP (TITLEBAR_H + 6)
#define CIRCLE_R 16
#define FOOTERBAR_H (240 - YTOP - ICON_H * 4 - 4)

void spi_display::drawIcon(int x, int y, bool keyPressed, String caption, uint8_t paletteNum)
{
	if (caption.length() == 0)
	{
		caption = "-";
	}
	else if (caption.length() > 5)
	{
		caption = caption.substring(0, 5);
	}
	int tx = ((ICON_W - 2) - sprite->textWidth(caption)) / 2 - 1;
	int xp = x * ICON_W + XLEFT + 2;
	int yp = y * ICON_H + YTOP + 2;
	if (keyPressed)
	{
		iconPush->pushSprite(xp - 2, yp - 2);
		// sprite->fillRect(xp, yp, ICON_W - 4, ICON_H - 4, ForeColor);
		// sprite->setTextColor(BackColor);
	}
	else
	{
		iconWaku->pushSprite(xp - 2, yp - 2);
		// sprite->drawRect(xp, yp, ICON_W - 4, ICON_H - 4, ForeColor);
		sprite->setTextColor(paletteNum);
		sprite->drawString(caption, xp + tx, yp + 12);
	}
}
void spi_display::drawRIcon(int index, bool keyPressed, String caption, uint8_t paletteNum)
{
	if (caption.length() == 0)
	{
		caption = "-";
	}
	else if (caption.length() > 3)
	{
		caption = caption.substring(0, 3);
	}
	int tx = ((CIRCLE_R * 2) - sprite->textWidth(caption)) / 2 - 1;
	int xp = 4 * ICON_W + XLEFT + 4 + CIRCLE_R;
	int yp = YTOP + 30 + (ICON_W + 18) * index;
	if (keyPressed)
	{
		// sprite->fillCircle(xp, yp, CIRCLE_R, ForeColor);
		iconRotaryActive->pushSprite(xp - 20, yp - 20);
		sprite->setTextColor(P_WHITE);
	}
	else
	{
		iconRotary->pushSprite(xp - 20, yp - 20);
		// sprite->drawCircle(xp, yp, CIRCLE_R, ForeColor);
		sprite->setTextColor(paletteNum);
	}
	sprite->drawString(caption, xp + tx - CIRCLE_R, yp - 8);
}
void spi_display::drawDisp(bool *keyPressed, CompleteProfile *profile)
{
	if (!display || !sprite)
	{
		Serial.println("ERROR: display or sprite is null!");
		return;
	}
	String cap = profile->caption;
	sprite->fillScreen(P_BLACK);

	sprite->fillRect(0, 0, 240, TITLEBAR_H, profile->barPalNum);
	sprite->setTextColor(profile->paletteNum);
	sprite->drawString(cap, 8, 0);

	sprite->fillRect(0, 240 - FOOTERBAR_H, 240, FOOTERBAR_H, P_DARKBLUE);

	int idx = 0;

	uint8_t bc = P_BLACK;
	uint8_t tc = P_WHITE;

	for (int idx = 0; idx < 16; idx++)
	{
		KeyConfig key = profile->keys[idx];
		int x = idx % 4;
		int y = idx / 4;
		drawIcon(x, y, keyPressed[idx], key.caption, key.paletteNum);
	}

	int ridx = profile->SelectedRotaryIndex;
	if ((ridx < 0) || (ridx >= 3))
	{
		ridx = 0;
		profile->SelectedRotaryIndex = 0;
	}

	int rindex = profile->SelectedRotaryIndex;
	for (int i = 0; i < 3; i++)
	{
		drawRIcon(i, (i == rindex), profile->rotaries[i].caption, profile->rotaries[i].paletteNum);
	}
	sprite->pushSprite(0, 0);
}

void spi_display::drawDisp(CompleteProfile *profile)
{
	bool keyPressed[KEY_MATRIX_SIZE] = {0};
	spi_display::drawDisp(keyPressed, profile);
}