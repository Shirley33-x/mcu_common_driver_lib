#include "oled.h"
#include "i2c.h"

#define OLED_ADDR 0x78

static void OLED_WriteCmd(uint8_t cmd)
{
    I2C_Start();
    I2C_WriteByte(OLED_ADDR);
    I2C_WaitAck();
    I2C_WriteByte(0x00);
    I2C_WaitAck();
    I2C_WriteByte(cmd);
    I2C_WaitAck();
    I2C_Stop();
}

void OLED_Init(void)
{
    I2C_GPIO_Init();
    OLED_WriteCmd(0xAE);
    OLED_WriteCmd(0xD5);
    OLED_WriteCmd(0x80);
    OLED_WriteCmd(0xA8);
    OLED_WriteCmd(0x3F);
    OLED_WriteCmd(0xD3);
    OLED_WriteCmd(0x00);
    OLED_WriteCmd(0x40);
    OLED_WriteCmd(0xA1);
    OLED_WriteCmd(0xC8);
    OLED_WriteCmd(0xDA);
    OLED_WriteCmd(0x12);
    OLED_WriteCmd(0x81);
    OLED_WriteCmd(0xCF);
    OLED_WriteCmd(0xD9);
    OLED_WriteCmd(0xF1);
    OLED_WriteCmd(0xDB);
    OLED_WriteCmd(0x30);
    OLED_WriteCmd(0xAF);
    OLED_WriteCmd(0x20);
    OLED_WriteCmd(0x00);
}

void OLED_Clear(void)
{
    uint8_t page,col;
    for(page=0;page<8;page++)
    {
        OLED_WriteCmd(0xb0+page);
        OLED_WriteCmd(0x00);
        OLED_WriteCmd(0x10);
        for(col=0;col<128;col++)
        {
            I2C_Start();
            I2C_WriteByte(OLED_ADDR);
            I2C_WaitAck();
            I2C_WriteByte(0x40);
            I2C_WaitAck();
            I2C_WriteByte(0x00);
            I2C_WaitAck();
            I2C_Stop();
        }
    }
}