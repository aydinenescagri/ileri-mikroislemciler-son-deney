#ifndef LCD_H
#define LCD_H
#include <stdint.h>
/* RS=PB0, E=PB1, D4..D7=PB4..PB7, RW=GND */
void clock_16mhz(void);
void delay_us(uint32_t us);
void delay_ms(uint32_t ms);
void lcd_init(void);
void lcd_goto(uint8_t row, uint8_t col);
void lcd_print(const char *s);
void lcd_line(uint8_t row, const char *s);   /* satiri yazar, kalanini bosluk yapar */
#endif
