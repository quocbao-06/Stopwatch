#include "lcd.h"
#include <stdio.h>

/* ==== PIN ==== */
#define LCD_CS_PORT   GPIOA
#define LCD_CS_PIN    GPIO_PIN_4

#define LCD_RS_PORT   GPIOA
#define LCD_RS_PIN    GPIO_PIN_1

#define LCD_RST_PORT  GPIOA
#define LCD_RST_PIN   GPIO_PIN_2

#define CS_LOW()   HAL_GPIO_WritePin(LCD_CS_PORT, LCD_CS_PIN, GPIO_PIN_RESET)
#define CS_HIGH()  HAL_GPIO_WritePin(LCD_CS_PORT, LCD_CS_PIN, GPIO_PIN_SET)

#define RS_CMD()   HAL_GPIO_WritePin(LCD_RS_PORT, LCD_RS_PIN, GPIO_PIN_RESET)
#define RS_DATA()  HAL_GPIO_WritePin(LCD_RS_PORT, LCD_RS_PIN, GPIO_PIN_SET)

#define RST_LOW()  HAL_GPIO_WritePin(LCD_RST_PORT, LCD_RST_PIN, GPIO_PIN_RESET)
#define RST_HIGH() HAL_GPIO_WritePin(LCD_RST_PORT, LCD_RST_PIN, GPIO_PIN_SET)

/* ==== SPI HANDLE ==== */
extern SPI_HandleTypeDef hspi1;

/* ==== PRIVATE FUNCTION ==== */
static void LCD_SetWindow(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2);
static void LCD_WriteData16(uint16_t data);

/* ===================================================== */
/* ================= CORE =============================== */
/* ===================================================== */

static void LCD_Reset(void)
{
    RST_LOW(); HAL_Delay(10);
    RST_HIGH(); HAL_Delay(50);
}

static void LCD_WriteData16(uint16_t data)
{
    uint8_t buf[2] = {data >> 8, data & 0xFF};

    CS_LOW();
    RS_DATA();
    HAL_SPI_Transmit(&hspi1, buf, 2, 100);
    CS_HIGH();
}

static void LCD_WriteReg(uint16_t reg, uint16_t data)
{
    CS_LOW();
    RS_CMD();
    uint8_t cmd[2] = {reg >> 8, reg & 0xFF};
    HAL_SPI_Transmit(&hspi1, cmd, 2, 100);
    CS_HIGH();

    LCD_WriteData16(data);
}

void LCD_Init(void)
{
    LCD_Reset();

    LCD_WriteReg(0x01, 0x001C);	// Hướng quét màn hình LCD và số dòng hiển thị
    LCD_WriteReg(0x02, 0x0100);	// Thiết lập đảo cực vì LCD không chịu được điện áp DC liên tục
    LCD_WriteReg(0x03, 0x1028); // Cách ghi dữ liệu vào bộ nhớ pixel của GRAM
    LCD_WriteReg(0x08, 0x0808);	// Thiết số dòng phụ trước và sau tín hiệu VSYNC để ổn định tín hiệu
    LCD_WriteReg(0x0F, 0x0D01);	// Điều khiển bộ dao động nội, phải đợi ít nhất 10ms để clock ổn định

    HAL_Delay(50);

    LCD_WriteReg(0x10, 0x0A00);	// Thiết lập bộ khuếch đại nguồn và chế độ sleep
    LCD_WriteReg(0x11, 0x1038); // Điều khiển nguồn analog bên trong LCD, bật booster
    LCD_WriteReg(0x12, 0x1121);	// Điều chỉnh mức boost và tần số bơm của các mạch tăng áp.
    LCD_WriteReg(0x13, 0x0066); // Dùng để chỉnh điện áp GVDD, tức là nguồn gamma voltage của LCD.

    HAL_Delay(50);

    LCD_WriteReg(0x07, 0x1017);	// Bật/tắt màn hình, quy định số màu, quét dòng, đảo mức
}

/* ===================================================== */

static void LCD_SetWindow(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
    LCD_WriteReg(0x36, x2);	// Cột kết thúc
    LCD_WriteReg(0x37, x1);	// Cột bắt đầu
    LCD_WriteReg(0x38, y2);	// Hàng kết thúc	phần giới hạn vùng ghi pixel trong GRAM.
    LCD_WriteReg(0x39, y1); // Hàng bắt dầu

    LCD_WriteReg(0x20, x1);	// địa chỉ bắt đầu theo cột / X
    LCD_WriteReg(0x21, y1); // địa chỉ bắt đầu theo hàng / Y

    CS_LOW();
    RS_CMD();
    uint8_t cmd[2] = {0x00, 0x22};	// Cổng truy cập vào GRAM
    HAL_SPI_Transmit(&hspi1, cmd, 2, 100);
    CS_HIGH();
}

void LCD_Fill(uint16_t color)
{
    LCD_SetWindow(0, 0, 175, 219);

    CS_LOW();
    RS_DATA();

    uint8_t buf[2] = {color >> 8, color & 0xFF};

    for (uint32_t i = 0; i < 176 * 220; i++)
        HAL_SPI_Transmit(&hspi1, buf, 2, 10);

    CS_HIGH();
}

/* ===================================================== */
/* ================= FONT =============================== */
/* ===================================================== */

static const uint8_t font5x7[18][5] = {
    {0x3E,0x51,0x49,0x45,0x3E},{0x00,0x42,0x7F,0x40,0x00},
    {0x42,0x61,0x51,0x49,0x46},{0x21,0x41,0x45,0x4B,0x31},
    {0x18,0x14,0x12,0x7F,0x10},{0x27,0x45,0x45,0x45,0x39},
    {0x3C,0x4A,0x49,0x49,0x30},{0x01,0x71,0x09,0x05,0x03},
    {0x36,0x49,0x49,0x49,0x36},{0x06,0x49,0x49,0x29,0x1E},

    {0x00,0x36,0x36,0x00,0x00},
    {0x01,0x01,0x7F,0x01,0x01},{0x00,0x41,0x7F,0x41,0x00},
    {0x7F,0x02,0x04,0x02,0x7F},{0x7F,0x49,0x49,0x49,0x41},
    {0x7F,0x40,0x40,0x40,0x40},{0x7E,0x11,0x11,0x11,0x7E},
    {0x7F,0x09,0x09,0x09,0x06}
};

static uint8_t getFontIndex(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c == ':') return 10;
    if (c == 'T') return 11;
    if (c == 'I') return 12;
    if (c == 'M') return 13;
    if (c == 'E') return 14;
    if (c == 'L') return 15;
    if (c == 'A') return 16;
    if (c == 'P') return 17;
    return 255;
}

#define BUF_SIZE 256
uint8_t spiBuf[BUF_SIZE];
int idx = 0;


void LCD_DrawChar_Block(uint16_t x, uint16_t y, char c,
                        uint16_t color, uint16_t bg, uint8_t size)
{
    uint8_t index = getFontIndex(c);
    if(index == 255) return;

    uint16_t w = 5 * size;
    uint16_t h = 8 * size;

    LCD_SetWindow(x, y, x + w - 1, y + h - 1);

    CS_LOW();
    RS_DATA();

    idx = 0;
    // DUYỆT THEO CỘT TRƯỚC

    for(int i = 0; i < 5; i++) // từng cột font
    {
    	for(int sy = 0; sy < size; sy++) // scale Y
        {
        	for(int j = 0; j < 8; j++) // từng dòng font
            {
                uint16_t pixelColor =
                    (font5x7[index][i] & (1 << j)) ? color : bg;

                uint8_t hi = pixelColor >> 8;
                uint8_t lo = pixelColor & 0xFF;


                	for(int sx = 0; sx < size; sx++) // scale X
                {
                		spiBuf[idx++] = hi;
                		spiBuf[idx++] = lo;

                		if(idx >= BUF_SIZE)
                		 {
                		    HAL_SPI_Transmit(&hspi1, spiBuf, idx, 50);
                		    idx = 0;
                		  }
                }
            }
        }
    }
    if(idx > 0)
        {
            HAL_SPI_Transmit(&hspi1, spiBuf, idx, 500);
            idx = 0;
        }
    CS_HIGH();
}

void LCD_DrawText(uint16_t x, uint16_t y, char *str, uint16_t color, uint16_t bg, uint8_t size)
{
    while (*str)
    {
        LCD_DrawChar_Block(x, y, *str, color, bg, size);
        x += 6 * size;
        str++;
    }
}


// New
void LCD_WriteColor(uint16_t color, uint32_t count)
{
    uint8_t hi = color >> 8;
    uint8_t lo = color & 0xFF;

    CS_LOW();
    RS_DATA();

    idx = 0; //  reset từ đầu

    while(count > 0)
    {
        spiBuf[idx++] = hi;
        spiBuf[idx++] = lo;

        if(idx >= BUF_SIZE)
        {
            HAL_SPI_Transmit(&hspi1, spiBuf, idx, 50);
            idx = 0;
        }

        count--;
    }

    // gửi phần còn lại
    if(idx > 0)
    {
        HAL_SPI_Transmit(&hspi1, spiBuf, idx, 50);
        idx = 0;
    }

    CS_HIGH();
}


void LCD_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color)
{
    if (x >= 176 || y >= 220) return;

    if ((x + w - 1) >= 176) w = 176 - x;
    if ((y + h - 1) >= 220) h = 220 - y;

    LCD_SetWindow(x, y, x + w - 1, y + h - 1);

    LCD_WriteColor(color, (uint32_t)w * h);
}

/* ===================================================== */
/* ================= UI ================================ */
/* ===================================================== */

void LCD_DrawUI_BASE()
{
    LCD_Fill(BLACK);
    LCD_DrawText(10, 10, "TIME:", WHITE, BLACK, 3);
    LCD_DrawText(10, 110, "LAP:", WHITE, BLACK, 3);
}

void LCD_Show_RUN(uint8_t m, uint8_t s, uint8_t ms)
{
    char buf[12];
    sprintf(buf, "%02d:%02d:%02d", m, s, ms);
    LCD_DrawText(10, 60, buf, WHITE, BLACK, 3);
}


void LCD_Show_LAP(uint8_t lm, uint8_t ls, uint8_t lms)
{
    char buf[12];
    sprintf(buf, "%02d:%02d:%02d", lm, ls, lms);
    LCD_DrawText(10, 150, buf, WHITE, BLACK, 3);
}
