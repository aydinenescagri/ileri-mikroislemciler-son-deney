#include "TM4C123GH6PM.h"
#include "lcd.h"

#define RS 0x01
#define EN 0x02

void clock_16mhz(void) {             /* dahili 16 MHz osilator, PLL kapali */
    SYSCTL->RCC2 = 0x07C06810;
    SYSCTL->RCC  = 0x078E3AD1;
}

void delay_us(uint32_t us) {         /* SysTick, 16 MHz */
    while (us--) {
        SysTick->LOAD = 16 - 1;
        SysTick->VAL  = 0;
        SysTick->CTRL = 5;
        while (!(SysTick->CTRL & 0x10000)) {}
    }
    SysTick->CTRL = 0;
}

void delay_ms(uint32_t ms) { while (ms--) delay_us(1000); }

static void nibble(uint8_t n, uint8_t rs) {
    GPIOB->DATA = (GPIOB->DATA & ~0xF3u) | (uint32_t)(n << 4) | (rs ? RS : 0);
    GPIOB->DATA |= EN;  delay_us(2);
    GPIOB->DATA &= ~EN; delay_us(50);
}

static void send(uint8_t b, uint8_t rs) {
    nibble(b >> 4, rs);
    nibble(b & 0x0F, rs);
}

void lcd_init(void) {
    SYSCTL->RCGCGPIO |= 0x02;
    while (!(SYSCTL->PRGPIO & 0x02)) {}
    GPIOB->AMSEL &= ~0xF3u;
    GPIOB->AFSEL &= ~0xF3u;
    GPIOB->DIR   |= 0xF3;
    GPIOB->DEN   |= 0xF3;

    delay_ms(50);
    nibble(0x3, 0); delay_ms(5);
    nibble(0x3, 0); delay_us(150);
    nibble(0x3, 0);
    nibble(0x2, 0);                  /* 4 bit mod */
    send(0x28, 0);
    send(0x0C, 0);
    send(0x06, 0);
    send(0x01, 0); delay_ms(2);
}

void lcd_goto(uint8_t row, uint8_t col) {
    send((uint8_t)(0x80 + (row ? 0x40 : 0) + col), 0);
}

void lcd_print(const char *s) { while (*s) send((uint8_t)*s++, 1); }

void lcd_line(uint8_t row, const char *s) {
    uint8_t i;
    lcd_goto(row, 0);
    for (i = 0; i < 16; i++) send(*s ? (uint8_t)*s++ : ' ', 1);
}
