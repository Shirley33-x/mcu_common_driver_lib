#include "i2c.h"
#include "stm32f10x.h"

// 模拟I2C引脚 PB6 SCL PB7 SDA
#define I2C_SCL_PIN GPIO_Pin_6
#define I2C_SDA_PIN GPIO_Pin_7
#define I2C_GPIO_PORT GPIOB

void I2C_GPIO_Init(void)
{
    GPIO_InitTypeDef gpioCfg;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    gpioCfg.GPIO_Pin = I2C_SCL_PIN | I2C_SDA_PIN;
    gpioCfg.GPIO_Mode = GPIO_Mode_Out_OD;
    gpioCfg.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(I2C_GPIO_PORT, &gpioCfg);
    GPIO_SetBits(I2C_GPIO_PORT, I2C_SCL_PIN);
    GPIO_SetBits(I2C_GPIO_PORT, I2C_SDA_PIN);
}

static void I2C_Delay(void)
{
    uint16_t i;
    for(i=0;i<100;i++);
}

void I2C_Start(void)
{
    GPIO_SetBits(I2C_GPIO_PORT,I2C_SDA_PIN);
    GPIO_SetBits(I2C_GPIO_PORT,I2C_SCL_PIN);
    I2C_Delay();
    GPIO_ResetBits(I2C_GPIO_PORT,I2C_SDA_PIN);
    I2C_Delay();
    GPIO_ResetBits(I2C_GPIO_PORT,I2C_SCL_PIN);
}

void I2C_Stop(void)
{
    GPIO_ResetBits(I2C_GPIO_PORT,I2C_SDA_PIN);
    GPIO_SetBits(I2C_GPIO_PORT,I2C_SCL_PIN);
    I2C_Delay();
    GPIO_SetBits(I2C_GPIO_PORT,I2C_SDA_PIN);
    I2C_Delay();
}

void I2C_WriteByte(uint8_t dat)
{
    uint8_t i;
    for(i=0;i<8;i++)
    {
        GPIO_ResetBits(I2C_GPIO_PORT,I2C_SCL_PIN);
        if(dat & 0x80)
            GPIO_SetBits(I2C_GPIO_PORT,I2C_SDA_PIN);
        else
            GPIO_ResetBits(I2C_GPIO_PORT,I2C_SDA_PIN);
        dat <<= 1;
        I2C_Delay();
        GPIO_SetBits(I2C_GPIO_PORT,I2C_SCL_PIN);
        I2C_Delay();
    }
}

uint8_t I2C_WaitAck(void)
{
    uint16_t t = 0;
    GPIO_SetBits(I2C_GPIO_PORT,I2C_SDA_PIN);
    I2C_Delay();
    GPIO_SetBits(I2C_GPIO_PORT,I2C_SCL_PIN);
    I2C_Delay();
    while(GPIO_ReadInputDataBit(I2C_GPIO_PORT,I2C_SDA_PIN) && t<200)
    {
        t++;
    }
    GPIO_ResetBits(I2C_GPIO_PORT,I2C_SCL_PIN);
    if(t>=200) return 1;
    return 0;
}