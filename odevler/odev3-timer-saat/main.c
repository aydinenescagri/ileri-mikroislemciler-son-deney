/* Odev 3: Timer kesmesi ile saat, LCD'ye yazma */
#include <stdio.h>
#include "TM4C123GH6PM.h"
#include "lcd.h"

static volatile uint32_t saniye = 12 * 3600;   /* baslangic 12:00:00 */
static volatile uint8_t yenile = 1;

void TIMER0A_Handler(void) {
    TIMER0->ICR = 1;
    saniye = (saniye + 1) % 86400;
    yenile = 1;
}

int main(void) {
    char buf[20];
    uint32_t s;

    clock_16mhz();
    lcd_init();
    lcd_line(0, "SAAT");

    SYSCTL->RCGCTIMER |= 1;
    while (!(SYSCTL->PRTIMER & 1)) {}
    TIMER0->CTL   = 0;
    TIMER0->CFG   = 0;                 /* 32 bit */
    TIMER0->TAMR  = 2;                 /* periyodik */
    TIMER0->TAILR = 16000000 - 1;      /* 1 saniye */
    TIMER0->ICR   = 1;
    TIMER0->IMR   = 1;
    NVIC_EnableIRQ(TIMER0A_IRQn);
    TIMER0->CTL   = 1;

    while (1) {
        if (yenile) {
            yenile = 0;
            s = saniye;
            sprintf(buf, "%02u:%02u:%02u", (unsigned)(s / 3600),
                    (unsigned)(s / 60 % 60), (unsigned)(s % 60));
            lcd_line(1, buf);
        }
    }
}
