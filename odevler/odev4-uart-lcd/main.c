/* Odev 4: SharpDevelop'tan UART ile veri ve saat alip LCD'ye yazma
   "Shh:mm:ss\n" saati ayarlar, "Vmetin\n" metni yazar. 9600 8N1 */
#include <stdio.h>
#include <string.h>
#include "TM4C123GH6PM.h"
#include "lcd.h"

static volatile uint32_t saniye = 0;
static volatile uint8_t yenile = 1, hazir = 0;
static char rx[24];

void TIMER0A_Handler(void) {
    TIMER0->ICR = 1;
    saniye = (saniye + 1) % 86400;
    yenile = 1;
}

void UART0_Handler(void) {
    static uint8_t n = 0;
    UART0->ICR = 0x50;
    while (!(UART0->FR & 0x10)) {
        char c = (char)(UART0->DR & 0xFF);
        if (hazir) continue;           /* onceki mesaj islenmedi */
        if (c == '\n') { rx[n] = 0; n = 0; hazir = 1; }
        else if (c != '\r' && n < sizeof(rx) - 1) rx[n++] = c;
    }
}

static void uart_init(void) {
    SYSCTL->RCGCUART |= 1;
    SYSCTL->RCGCGPIO |= 1;
    while (!(SYSCTL->PRUART & 1) || !(SYSCTL->PRGPIO & 1)) {}
    GPIOA->AFSEL |= 3;
    GPIOA->PCTL = (GPIOA->PCTL & ~0xFFu) | 0x11;
    GPIOA->DEN |= 3;
    UART0->CTL  = 0;
    UART0->IBRD = 104;
    UART0->FBRD = 11;
    UART0->LCRH = 0x70;
    UART0->CC   = 0;
    UART0->IM   = 0x50;                /* RX ve zaman asimi kesmesi */
    UART0->CTL  = 0x301;
    NVIC_EnableIRQ(UART0_IRQn);
}

static void timer_init(void) {
    SYSCTL->RCGCTIMER |= 1;
    while (!(SYSCTL->PRTIMER & 1)) {}
    TIMER0->CTL   = 0;
    TIMER0->CFG   = 0;
    TIMER0->TAMR  = 2;
    TIMER0->TAILR = 16000000 - 1;
    TIMER0->ICR   = 1;
    TIMER0->IMR   = 1;
    NVIC_EnableIRQ(TIMER0A_IRQn);
    TIMER0->CTL   = 1;
}

int main(void) {
    char buf[20];
    unsigned h, m, sn;
    uint32_t s;

    clock_16mhz();
    lcd_init();
    lcd_line(0, "Veri bekleniyor");
    uart_init();
    timer_init();

    while (1) {
        if (hazir) {
            if (rx[0] == 'S' && sscanf(rx + 1, "%u:%u:%u", &h, &m, &sn) == 3
                && h < 24 && m < 60 && sn < 60) {
                TIMER0->TAV = 16000000 - 1;
                saniye = h * 3600 + m * 60 + sn;
                yenile = 1;
            } else if (rx[0] == 'V') {
                lcd_line(0, rx + 1);
            }
            hazir = 0;
        }
        if (yenile) {
            yenile = 0;
            s = saniye;
            sprintf(buf, "%02u:%02u:%02u", (unsigned)(s / 3600),
                    (unsigned)(s / 60 % 60), (unsigned)(s % 60));
            lcd_line(1, buf);
        }
    }
}
