#include <stdint.h>

extern uint32_t _data_start;
extern uint32_t _data_end;
extern uint32_t _data_flash;
extern uint32_t _bss_start;
extern uint32_t _bss_end;

extern uint32_t _stack_top;

extern int main(void);

typedef void (*isr_t)(void);

void reset_handler(void);

__attribute__((section(".vectors")))
isr_t vector_table[] = {
    (isr_t)&_stack_top,
    reset_handler,
    0,
    0
};


void reset_handler() {
    uint32_t * src;
    uint32_t * dst;

    src = &_data_flash;
    dst = &_data_start;
    while (dst != &_data_end)
    {
        *dst = *src;
        src++; 
        dst++;
    }   
    dst = &_bss_start;
    while (dst != &_bss_end)
    {
        *dst = 0;
        dst++;
    }
    main();
}