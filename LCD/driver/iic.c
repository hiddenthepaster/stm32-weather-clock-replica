#include "iic.h"
#include "delay.h"
#include <string.h>

#define AT24C02_ADDR_WRITE   0xA0
#define AT24C02_ADDR_READ    0xA1
#define AT24C02_PAGE_SIZE    8
#define AT24C02_TOTAL_SIZE   256

/* ========== 基础 I2C 工具 ========== */

void i2c2_init(void)
{
    GPIO_InitTypeDef  GPIO_InitStructure;
    I2C_InitTypeDef   I2C_InitStructure;

    /* 1. 时钟：GPIOB 在 AHB1，I2C2 在 APB1 */
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C2, ENABLE);

    /* 2. PB10 / PB11 复用为 I2C2 */
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource10, GPIO_AF_I2C2);
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource11, GPIO_AF_I2C2);

    GPIO_InitStructure.GPIO_Pin   = GPIO_Pin_10 | GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_OD;   // I2C 必须是开漏
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_UP;    // 上拉（外部有上拉电阻更好）
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    /* 3. I2C2 参数 */
    I2C_DeInit(I2C2);                                  // 先复位
    I2C_InitStructure.I2C_Mode                = I2C_Mode_I2C;
    I2C_InitStructure.I2C_DutyCycle           = I2C_DutyCycle_2;
    I2C_InitStructure.I2C_OwnAddress1         = 0x00;  // 主机自身地址，随便
    I2C_InitStructure.I2C_Ack                 = I2C_Ack_Enable;
    I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;
    I2C_InitStructure.I2C_ClockSpeed          = 100000; // 100kHz 标准模式（可改 400k）
    I2C_Init(I2C2, &I2C_InitStructure);

    /* 4. 使能 I2C2 */
    I2C_Cmd(I2C2, ENABLE);
}

static uint8_t I2C2_WaitEvent(uint32_t event, uint32_t timeout)
{
    while (!I2C_CheckEvent(I2C2, event))
    {
        if (--timeout == 0) return 1;
    }
    return 0;
}

static uint8_t I2C2_Start(void)
{
    I2C_GenerateSTART(I2C2, ENABLE);
    return I2C2_WaitEvent(I2C_EVENT_MASTER_MODE_SELECT, 100000);
}

static uint8_t I2C2_SendByte(uint8_t data)
{
    I2C_SendData(I2C2, data);
    return I2C2_WaitEvent(I2C_EVENT_MASTER_BYTE_TRANSMITTED, 100000);
}

/* ========== 页写（1~8 字节，不跨页） ========== */
static uint8_t at24c02_write_page(uint8_t mem_addr, const uint8_t *buf, uint8_t len)
{
    if (len == 0 || len > AT24C02_PAGE_SIZE) return 1;
    if ((mem_addr % AT24C02_PAGE_SIZE) + len > AT24C02_PAGE_SIZE) return 1;

    if (I2C2_Start()) return 1;
    I2C_Send7bitAddress(I2C2, AT24C02_ADDR_WRITE, I2C_Direction_Transmitter);
    if (I2C2_WaitEvent(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED, 100000)) return 1;

    if (I2C2_SendByte(mem_addr)) return 1;
    for (uint8_t i = 0; i < len; i++)
    {
        if (I2C2_SendByte(buf[i])) return 1;
    }

    I2C_GenerateSTOP(I2C2, ENABLE);
    return 0;
}

/* ========== 任意长度写（自动分页） ========== */
uint8_t at24c02_write(uint8_t mem_addr, const uint8_t *buf, uint16_t len)
{
    if (buf == NULL || len == 0) return 1;
    if ((uint32_t)mem_addr + len > AT24C02_TOTAL_SIZE) return 1;

    while (len > 0)
    {
        uint8_t page_remain = AT24C02_PAGE_SIZE - (mem_addr % AT24C02_PAGE_SIZE);
        uint8_t chunk = (len > page_remain) ? page_remain : (uint8_t)len;

        if (at24c02_write_page(mem_addr, buf, chunk)) return 1;

        delay_ms(6);   // AT24C02 内部编程最大 5ms，留余量

        mem_addr += chunk;
        buf      += chunk;
        len      -= chunk;
    }
    return 0;
}

/* ========== 任意长度读（无页限制） ========== */
uint8_t at24c02_read(uint8_t mem_addr, uint8_t *buf, uint16_t len)
{
    if (buf == NULL || len == 0) return 1;
    if ((uint32_t)mem_addr + len > AT24C02_TOTAL_SIZE) return 1;

    // 伪写设置地址
    if (I2C2_Start()) return 1;
    I2C_Send7bitAddress(I2C2, AT24C02_ADDR_WRITE, I2C_Direction_Transmitter);
    if (I2C2_WaitEvent(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED, 100000)) return 1;
    if (I2C2_SendByte(mem_addr)) return 1;

    // 重 START 转读
    if (I2C2_Start()) return 1;
    I2C_Send7bitAddress(I2C2, AT24C02_ADDR_READ, I2C_Direction_Receiver);
    if (I2C2_WaitEvent(I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED, 100000)) return 1;

    for (uint16_t i = 0; i < len; i++)
    {
        if (i == len - 1)
        {
            I2C_AcknowledgeConfig(I2C2, DISABLE);
            I2C_GenerateSTOP(I2C2, ENABLE);
        }
        else
        {
            I2C_AcknowledgeConfig(I2C2, ENABLE);
        }
        if (I2C2_WaitEvent(I2C_EVENT_MASTER_BYTE_RECEIVED, 100000)) return 1;
        buf[i] = I2C_ReceiveData(I2C2);
    }

    I2C_AcknowledgeConfig(I2C2, ENABLE);
    return 0;
}

/* 单字节兼容接口 */
uint8_t at24c02_write_byte(uint8_t mem_addr, uint8_t data)
{
    return at24c02_write(mem_addr, &data, 1);
}

uint8_t at24c02_read_byte(uint8_t mem_addr)
{
    uint8_t d = 0;
    at24c02_read(mem_addr, &d, 1);
    return d;
}


