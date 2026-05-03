#ifndef __OLED_H__
#define __OLED_H__

#include "stm32f1xx_hal.h"

#define OLED_I2C_ADDR 0x3C
extern I2C_HandleTypeDef hi2c1;

void OLED_Init(void);
void OLED_Clear(void);
void OLED_UpdateScreen(void);

void OLED_ShowChar(uint8_t x, uint8_t y, char chr);
void OLED_ShowStr(uint8_t x, uint8_t y, char* str);

// ÐÂÔö
void OLED_ShowNum(uint8_t x, uint8_t y, uint32_t num, uint8_t len);
void OLED_ShowHexNum(uint8_t x, uint8_t y, uint32_t num, uint8_t len);

#endif
