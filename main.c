#include <stdint.h>

// SIO
#define SIO_BASE        0xD0000000
#define GPIO_OE_SET   (*(volatile uint32_t *)(SIO_BASE + 0x024))
#define GPIO_OUT_SET  (*(volatile uint32_t *)(SIO_BASE + 0x014))
#define GPIO_OUT_CLR  (*(volatile uint32_t *)(SIO_BASE + 0x018))

// IO_BANK0
#define IO_BANK0_BASE   0x40014000
#define GPIO25_CTRL     (*(volatile uint32_t *)(IO_BANK0_BASE + (25*8) + 4))

// RESETS
#define RESETS_BASE     0x4000C000
#define RESET           (*(volatile uint32_t *)(RESETS_BASE + 0x00))
#define RESET_DONE      (*(volatile uint32_t *)(RESETS_BASE + 0x08))

void delay(uint32_t count) {
    for (volatile uint32_t i = 0; i < count; i++);
}

int main(void) {
    // Unreset IO_BANK0
    RESET &= ~(1 << 5);
    while (!(RESET_DONE & (1 << 5)));

    GPIO25_CTRL = 5;
    GPIO_OE_SET = (1 << 25);

    // Test : éteins juste la LED
    GPIO_OUT_CLR = (1 << 25);

    while (1) {
        GPIO_OUT_SET = (1 << 25);
        delay(1000000);
        GPIO_OUT_CLR = (1 << 25);
        delay(1000000);
    }
}