#include "st7735.h"
#include "delay.h"

#define CS_LOW()   GPIO_ResetBits(ST7735_PORT, ST7735_CS_PIN)
#define CS_HIGH()  GPIO_SetBits(ST7735_PORT, ST7735_CS_PIN)
#define RST_LOW()  GPIO_ResetBits(ST7735_PORT, ST7735_RST_PIN)
#define RST_HIGH() GPIO_SetBits(ST7735_PORT, ST7735_RST_PIN)
#define DC_LOW()   GPIO_ResetBits(ST7735_PORT, ST7735_DC_PIN)
#define DC_HIGH()  GPIO_SetBits(ST7735_PORT, ST7735_DC_PIN)


#define ST7735_X_OFFSET 2
#define ST7735_Y_OFFSET 1

/* ---------- SPI1 初始化 ---------- */
static void spi1_init(void)
{
    GPIO_InitTypeDef gpio;
    SPI_InitTypeDef spi;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1, ENABLE);

    GPIO_PinAFConfig(GPIOA, GPIO_PinSource5, GPIO_AF_SPI1);
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource7, GPIO_AF_SPI1);

    GPIO_StructInit(&gpio);
    gpio.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_7;
    gpio.GPIO_Mode = GPIO_Mode_AF;
    gpio.GPIO_OType = GPIO_OType_PP;
    gpio.GPIO_PuPd = GPIO_PuPd_UP;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &gpio);

    SPI_StructInit(&spi);
    spi.SPI_Direction = SPI_Direction_1Line_Tx;
    spi.SPI_Mode = SPI_Mode_Master;
    spi.SPI_DataSize = SPI_DataSize_8b;
    spi.SPI_CPOL = SPI_CPOL_Low;
    spi.SPI_CPHA = SPI_CPHA_1Edge;
    spi.SPI_NSS = SPI_NSS_Soft;
    spi.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_4; // 84M/4=21MHz，可改 /8
    spi.SPI_FirstBit = SPI_FirstBit_MSB;
    spi.SPI_CRCPolynomial = 7;
    SPI_Init(SPI1, &spi);

    SPI_Cmd(SPI1, ENABLE);
}

/* ---------- 控制脚初始化 ---------- */
static void lcd_ctrl_gpio_init(void)
{
    GPIO_InitTypeDef gpio;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);

    GPIO_StructInit(&gpio);
    gpio.GPIO_Pin = ST7735_CS_PIN | ST7735_RST_PIN | ST7735_DC_PIN;
    gpio.GPIO_Mode = GPIO_Mode_OUT;
    gpio.GPIO_OType = GPIO_OType_PP;
    gpio.GPIO_PuPd = GPIO_PuPd_UP;
    gpio.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(ST7735_PORT, &gpio);

    CS_HIGH();
    RST_HIGH();
    DC_HIGH();
}

/* ---------- 硬件 SPI 发送 ---------- */
static void spi_send_byte(uint8_t data)
{
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);
    SPI_I2S_SendData(SPI1, data);
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_BSY) == SET);
}

static void lcd_write_cmd(uint8_t cmd)
{
    DC_LOW();
    CS_LOW();
    spi_send_byte(cmd);
    CS_HIGH();
}

static void lcd_write_data(uint8_t data)
{
    DC_HIGH();
    CS_LOW();
    spi_send_byte(data);
    CS_HIGH();
}

static void lcd_write_data16(uint16_t data)
{
    lcd_write_data(data >> 8);
    lcd_write_data(data & 0xFF);
}

/* ---------- 窗口 ---------- */
void st7735_set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
    x0 += ST7735_X_OFFSET;
    x1 += ST7735_X_OFFSET;
    y0 += ST7735_Y_OFFSET;
    y1 += ST7735_Y_OFFSET;

    lcd_write_cmd(0x2A);
    lcd_write_data16(x0);
    lcd_write_data16(x1);

    lcd_write_cmd(0x2B);
    lcd_write_data16(y0);
    lcd_write_data16(y1);

    lcd_write_cmd(0x2C);
}
/* ---------- 全屏填充 ---------- */
void st7735_fill_screen(uint16_t color)
{
    st7735_set_window(0, 0, 127, 159); // 128x160，128x128 改 127,127

    DC_HIGH();
    CS_LOW();
    for (uint32_t i = 0; i < 128 * 160; i++)
    {
        spi_send_byte(color >> 8);
        spi_send_byte(color & 0xFF);
    }
    CS_HIGH();
}

/* ---------- 画点 ---------- */
void st7735_draw_pixel(uint16_t x, uint16_t y, uint16_t color)
{
    if (x >= 128 || y >= 160) return;
    st7735_set_window(x, y, x, y);
    lcd_write_data16(color);
}

/* ---------- 初始化 ---------- */
void st7735_init(void)
{
    lcd_ctrl_gpio_init();
    spi1_init();

    RST_HIGH();
    delay_ms(5);
    RST_LOW();
    delay_ms(20);
    RST_HIGH();
    delay_ms(150);

    lcd_write_cmd(0x01); // SWRESET
    delay_ms(150);

    lcd_write_cmd(0x11); // SLPOUT
    delay_ms(120);

    lcd_write_cmd(0xB1);
    lcd_write_data(0x01);
    lcd_write_data(0x2C);
    lcd_write_data(0x2D);

    lcd_write_cmd(0xB2);
    lcd_write_data(0x01);
    lcd_write_data(0x2C);
    lcd_write_data(0x2D);

    lcd_write_cmd(0xB3);
    lcd_write_data(0x01);
    lcd_write_data(0x2C);
    lcd_write_data(0x2D);
    lcd_write_data(0x01);
    lcd_write_data(0x2C);
    lcd_write_data(0x2D);

    lcd_write_cmd(0xB4);
    lcd_write_data(0x07);

    lcd_write_cmd(0xC0);
    lcd_write_data(0xA2);
    lcd_write_data(0x02);
    lcd_write_data(0x84);

    lcd_write_cmd(0xC1);
    lcd_write_data(0xC5);

    lcd_write_cmd(0xC2);
    lcd_write_data(0x0A);
    lcd_write_data(0x00);

    lcd_write_cmd(0xC3);
    lcd_write_data(0x8A);
    lcd_write_data(0x2A);

    lcd_write_cmd(0xC4);
    lcd_write_data(0x8A);
    lcd_write_data(0xEE);

    lcd_write_cmd(0xC5);
    lcd_write_data(0x0E);

    lcd_write_cmd(0x20);

    lcd_write_cmd(0x36);
    lcd_write_data(0xC0); // 方向，可改 0x08/0x68/0xA8

    lcd_write_cmd(0x3A);
    lcd_write_data(0x05); // 16bit RGB565

    lcd_write_cmd(0x2A);
    lcd_write_data(0x00);
    lcd_write_data(0x00);
    lcd_write_data(0x00);
    lcd_write_data(0x7F);

    lcd_write_cmd(0x2B);
    lcd_write_data(0x00);
    lcd_write_data(0x00);
    lcd_write_data(0x00);
    lcd_write_data(0x9F);

    lcd_write_cmd(0xE0);
    lcd_write_data(0x02);
    lcd_write_data(0x1C);
    lcd_write_data(0x07);
    lcd_write_data(0x12);
    lcd_write_data(0x37);
    lcd_write_data(0x32);
    lcd_write_data(0x29);
    lcd_write_data(0x2D);
    lcd_write_data(0x29);
    lcd_write_data(0x25);
    lcd_write_data(0x2B);
    lcd_write_data(0x39);
    lcd_write_data(0x00);
    lcd_write_data(0x01);
    lcd_write_data(0x03);
    lcd_write_data(0x10);

    lcd_write_cmd(0xE1);
    lcd_write_data(0x03);
    lcd_write_data(0x1D);
    lcd_write_data(0x07);
    lcd_write_data(0x06);
    lcd_write_data(0x2E);
    lcd_write_data(0x2C);
    lcd_write_data(0x29);
    lcd_write_data(0x2D);
    lcd_write_data(0x2E);
    lcd_write_data(0x2E);
    lcd_write_data(0x37);
    lcd_write_data(0x3F);
    lcd_write_data(0x00);
    lcd_write_data(0x00);
    lcd_write_data(0x02);
    lcd_write_data(0x10);

    lcd_write_cmd(0x13); // NORON
    delay_ms(10);

    lcd_write_cmd(0x29); // DISPON
    delay_ms(100);
}


void st7735_fill_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color)
{
    if (x >= 128 || y >= 160) return;
    if (x + w > 128) w = 128 - x;
    if (y + h > 160) h = 160 - y;
    if (w == 0 || h == 0) return;

    st7735_set_window(x, y, x + w - 1, y + h - 1);

    DC_HIGH();
    CS_LOW();
    for (uint32_t i = 0; i < (uint32_t)w * h; i++)
    {
        spi_send_byte(color >> 8);
        spi_send_byte(color & 0xFF);
    }
    CS_HIGH();
}
static void st7735_draw_font_model(uint16_t x, uint16_t y,
                                   uint16_t width, uint16_t height,
                                   const uint8_t *model,
                                   uint16_t color, uint16_t bg)
{
    uint16_t bytes_per_row = (width + 7) / 8;

    st7735_set_window(x, y, x + width - 1, y + height - 1);

    DC_HIGH();
    CS_LOW();

    for (uint16_t row = 0; row < height; row++)
    {
        const uint8_t *p = model + row * bytes_per_row;
        for (uint16_t col = 0; col < width; col++)
        {
            uint8_t bit = p[col / 8] & (0x80 >> (col % 8));
            uint16_t c = bit ? color : bg;
            spi_send_byte(c >> 8);
            spi_send_byte(c & 0xFF);
        }
    }

    CS_HIGH();
}


void st7735_draw_char_font(uint16_t x, uint16_t y, char ch,
                           uint16_t color, uint16_t bg,
                           const font_t *font)
{
    if (!font || !font->ascii_model) return;
    if (ch < 0x20 || ch > 0x7E) ch = '?';

    uint16_t w = font->size / 2;   // 8
    uint16_t h = font->size;       // 16
    uint16_t bytes_per_char = h * ((w + 7) / 8);

    const uint8_t *model = font->ascii_model + (ch - 0x20) * bytes_per_char;

    st7735_draw_font_model(x, y, w, h, model, color, bg);
}

void st7735_draw_chinese_font(uint16_t x, uint16_t y, const char *hz,
                              uint16_t color, uint16_t bg,
                              const font_t *font)
{
    if (!font || !font->chinese || !hz) return;

    const font_chinese_t *c = font->chinese;
    while (c->name != NULL)
    {
        if (strncmp(c->name, hz, 2) == 0)   // GB2312 汉字 2 字节
        {
            uint16_t w = font->size;
            uint16_t h = font->size;
            st7735_draw_font_model(x, y, w, h, c->model, color, bg);
            return;
        }
        c++;
    }
}

static bool is_gb2312(char ch)
{
    return ((unsigned char)ch >= 0xA1 && (unsigned char)ch <= 0xF7);
}

void st7735_draw_string_font(uint16_t x, uint16_t y, const char *str,
                             uint16_t color, uint16_t bg,
                             const font_t *font)
{
    if (!font) return;

    while (*str)
    {
        if (is_gb2312(*str))
        {
            // GB2312 汉字：2 字节
            if (x + font->size > 128) break;

            char hz[3] = { str[0], str[1], '\0' };
            st7735_draw_chinese_font(x, y, hz, color, bg, font);

            x += font->size;
            str += 2;
        }
        else
        {
            // ASCII：1 字节
            if (x + font->size / 2 > 128) break;

            st7735_draw_char_font(x, y, *str, color, bg, font);

            x += font->size / 2;
            str += 1;
        }
    }
}

void st7735_draw_image_bytes(uint16_t x, uint16_t y, uint16_t w, uint16_t h, const uint8_t *img)
{
    st7735_set_window(x, y, x + w - 1, y + h - 1);

    DC_HIGH();
    CS_LOW();
    for (uint32_t i = 0; i < (uint32_t)w * h; i++)
    {
        spi_send_byte(img[i * 2]);
        spi_send_byte(img[i * 2 + 1]);
    }
    CS_HIGH();
}