#ifndef SSD1315_H
#define SSD1315_H

#include "stm32l0xx_hal.h"

#define SSD1315_I2C_ADDR    0x78  /* 0x3C << 1 */
#define SSD1315_WIDTH       128
#define SSD1315_HEIGHT      64
#define SSD1315_PAGES       (SSD1315_HEIGHT / 8)

void SSD1315_Init(I2C_HandleTypeDef *hi2c);
void SSD1315_Clear(void);
void SSD1315_Fill(uint8_t pattern);
void SSD1315_SetCursor(uint8_t page, uint8_t col);
void SSD1315_WriteChar(char c);
void SSD1315_WriteString(const char *str);
void SSD1315_WriteStringOffset(uint8_t page, uint8_t col, uint8_t yoff, const char *str);
void SSD1315_WriteStringLarge(uint8_t page, uint8_t col, const char *str);
void SSD1315_WriteStringMedium(uint8_t page, uint8_t col, const char *str);
void SSD1315_DrawHLine(uint8_t x, uint8_t y, uint8_t w);
void SSD1315_DrawVLine(uint8_t x, uint8_t y, uint8_t h);
void SSD1315_DrawRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h);
void SSD1315_RenderStringBuf(uint8_t *buf, uint8_t col, const char *str, int8_t shift);
void SSD1315_FlushPage(uint8_t page, const uint8_t *buf);

#endif /* SSD1315_H */
