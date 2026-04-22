#ifndef __LCD_H
#define __LCD_H

#include "main.h"

/* ==== COLOR ==== */
#define BLACK   0x0000
#define WHITE   0xFFFF

/* ==== MODE ==== */
typedef enum {
    MODE_RUN,
    MODE_LAP
} DisplayMode;

/* ==== INIT ==== */
void LCD_Init(void);
void LCD_Fill(uint16_t color);
void LCD_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);

/* ==== DRAW ==== */
void LCD_DrawText(uint16_t x, uint16_t y, char *str, uint16_t color, uint16_t bg, uint8_t size);

/* ==== UI ==== */
void LCD_DrawUI_BASE(void);
void LCD_DrawUI_LAP(void);
void LCD_Show_RUN(uint8_t m, uint8_t s, uint8_t ms);
void LCD_Show_LAP(uint8_t lm, uint8_t ls, uint8_t lms);

#endif
