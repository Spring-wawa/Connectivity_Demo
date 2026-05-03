#include "oled.h"
#include "OLED_Font.h"  // 你的字库

uint8_t OLED_Buffer[1024]; // 128*64 /8

static void OLED_WriteCmd(uint8_t cmd)
{
    HAL_I2C_Mem_Write(&hi2c1, OLED_I2C_ADDR<<1, 0x00, I2C_MEMADD_SIZE_8BIT, &cmd, 1, HAL_MAX_DELAY);
}

static void OLED_WriteData(uint8_t data)
{
    HAL_I2C_Mem_Write(&hi2c1, OLED_I2C_ADDR<<1, 0x40, I2C_MEMADD_SIZE_8BIT, &data, 1, HAL_MAX_DELAY);
}

void OLED_Init(void)
{
    HAL_Delay(100);
    OLED_WriteCmd(0xAE);
    OLED_WriteCmd(0x20); OLED_WriteCmd(0x10);
    OLED_WriteCmd(0xB0);
    OLED_WriteCmd(0xC8);
    OLED_WriteCmd(0x00);
    OLED_WriteCmd(0x10);
    OLED_WriteCmd(0x40);
    OLED_WriteCmd(0x81); OLED_WriteCmd(0xFF);
    OLED_WriteCmd(0xA1);
    OLED_WriteCmd(0xA6);
    OLED_WriteCmd(0xA8); OLED_WriteCmd(0x3F);
    OLED_WriteCmd(0xA4);
    OLED_WriteCmd(0xD3); OLED_WriteCmd(0x00);
    OLED_WriteCmd(0xD5); OLED_WriteCmd(0xF0);
    OLED_WriteCmd(0xD9); OLED_WriteCmd(0x22);
    OLED_WriteCmd(0xDA); OLED_WriteCmd(0x12);
    OLED_WriteCmd(0xDB); OLED_WriteCmd(0x20);
    OLED_WriteCmd(0x8D); OLED_WriteCmd(0x14);
    OLED_WriteCmd(0xAF);

    for(int i=0;i<1024;i++) OLED_Buffer[i]=0x00;
    OLED_UpdateScreen();
}

void OLED_UpdateScreen(void)
{
    for(uint8_t page=0; page<8; page++)
    {
        OLED_WriteCmd(0xB0 + page);
        OLED_WriteCmd(0x00);
        OLED_WriteCmd(0x10);
        HAL_I2C_Mem_Write(&hi2c1, OLED_I2C_ADDR<<1, 0x40, I2C_MEMADD_SIZE_8BIT,
                          &OLED_Buffer[page*128], 128, HAL_MAX_DELAY);
    }
}

void OLED_Clear(void)
{
    for(int i=0;i<1024;i++) OLED_Buffer[i]=0x00;
    OLED_UpdateScreen();
}

// x = 行号(0~3), y = 列号(0~15)
void OLED_ShowChar(uint8_t x, uint8_t y, char chr)
{
    if(x>3 || y>15) return;  // 超出屏幕

    uint8_t col = y * 8;     // 列号转像素
    uint8_t page = x * 2;    // 行号转页号（8x16字，占2页）

    const uint8_t *p = OLED_F8x16[chr - 32];

    for(uint8_t i=0;i<8;i++)
    {
        OLED_Buffer[page*128 + col + i] = p[i];        // 上半页
        OLED_Buffer[(page+1)*128 + col + i] = p[i+8];  // 下半页
    }
}

// x = 行号(0~3), y = 列号(0~15)
void OLED_ShowStr(uint8_t x, uint8_t y, char* str)
{
    while(*str)
    {
        if(y>15){ y=0; x++; }
        if(x>3) break;
        OLED_ShowChar(x, y, *str);
        y++;
        str++;
    }
    OLED_UpdateScreen();
}

// 显示十进制数字
void OLED_ShowNum(uint8_t x, uint8_t y, uint32_t num, uint8_t len)
{
    char buf[11];
    buf[len]='\0';
    for(int i=len-1;i>=0;i--)
    {
        buf[i]='0'+(num%10);
        num/=10;
    }
    OLED_ShowStr(x, y, buf);
}

// 显示十六进制数字
void OLED_ShowHexNum(uint8_t x, uint8_t y, uint32_t num, uint8_t len)
{
    char buf[9];
    buf[len]='\0';
    for(int i=len-1;i>=0;i--)
    {
        uint8_t n=num&0xF;
        buf[i]=(n<10)?('0'+n):('A'+(n-10));
        num>>=4;
    }
    OLED_ShowStr(x, y, buf);
}