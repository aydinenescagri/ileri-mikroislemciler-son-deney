/* Odev 5: Dahili sicaklik sensorunu ADC ile oku, LCD'ye yaz, UART ile gonder */
#include <stdio.h>
#include "TM4C123GH6PM.h"
#include "lcd.h"

static void uart_init(void) {
    SYSCTL->RCGCUART |= 1;
    SYSCTL->RCGCGPIO |= 1;
    while (!(SYSCTL->PRUART & 1) || !(SYSCTL->PRGPIO & 1)) {}
    GPIOA->AFSEL |= 3;
    GPIOA->PCTL = (GPIOA->PCTL & ~0xFFu) | 0x11;
    GPIOA->DEN |= 3;
    UART0->CTL  = 0;
    UART0->IBRD = 104;                 /* 9600 baud */
    UART0->FBRD = 11;
    UART0->LCRH = 0x70;
    UART0->CC   = 0;
    UART0->CTL  = 0x301;
}

static void uart_print(const char *s) {
    while (*s) {
        while (UART0->FR & 0x20) {}
        UART0->DR = (uint8_t)*s++;
    }
}

static void adc_init(void) {
    SYSCTL->RCGCADC |= 1;
    while (!(SYSCTL->PRADC & 1)) {}
    ADC0->CC      = 1;                 /* PIOSC 16 MHz */
    ADC0->ACTSS  &= ~8u;
    ADC0->EMUX   &= ~0xF000u;          /* yazilimla tetikleme */
    ADC0->SSCTL3  = 0x0E;              /* TS0, IE0, END0 */
    ADC0->SAC     = 6;                 /* 64 ornek ortalama */
    ADC0->ACTSS  |= 8;
}

static uint32_t adc_oku(void) {
    uint32_t v;
    ADC0->PSSI = 8;
    while (!(ADC0->RIS & 8)) {}
    v = ADC0->SSFIFO3 & 0xFFF;
    ADC0->ISC = 8;
    return v;
}

int main(void) {
    char buf[24];
    uint32_t adc;
    int t10;

    clock_16mhz();
    lcd_init();
    uart_init();
    adc_init();

    while (1) {
        adc = adc_oku();
        t10 = 1475 - (int)(2475 * adc / 4096);     /* 0.1 derece */

        sprintf(buf, "ADC: %u", (unsigned)adc);
        lcd_line(0, buf);
        sprintf(buf, "Sicaklik: %d.%d C", t10 / 10, t10 % 10);
        lcd_line(1, buf);

        sprintf(buf, "A:%u T:%d.%d\n", (unsigned)adc, t10 / 10, t10 % 10);
        uart_print(buf);
        delay_ms(500);
    }
}
