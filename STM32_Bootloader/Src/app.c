/*
 * app.c
 *
 *  Created on: Oct 7, 2026
 *      Author: visha
 */


#include <stdint.h>

#include "app.h"
#include "uart.h"

#define SCB_VTOR   (*(volatile uint32_t *)0xE000ED08U)

#define APP_STACK_POINTER \
    (*(volatile uint32_t *)APP_START_ADDRESS)

#define APP_RESET_HANDLER \
    (*(volatile uint32_t *)(APP_START_ADDRESS + 4U))

static inline void set_msp(uint32_t value)
{
    __asm volatile
    (
        "msr msp, %0"
        :
        : "r" (value)
        : "memory"
    );
}

int application_is_valid(void)
{
    uint32_t stack_pointer;
    uint32_t reset_handler;

    stack_pointer = APP_STACK_POINTER;
    reset_handler = APP_RESET_HANDLER;

    /*
     * Stack must point somewhere inside SRAM.
     *
     * STM32F103C8:
     * SRAM = 0x20000000 - 0x20004FFF
     */

    if (stack_pointer < 0x20000000U ||
        stack_pointer > 0x20005000U)
    {
        return 0;
    }

    /*
     * Reset handler must point inside application Flash.
     */

    if (reset_handler < APP_START_ADDRESS ||
        reset_handler >= APP_END_ADDRESS)
    {
        return 0;
    }

    return 1;
}

void jump_to_application(void)
{
    uint32_t app_stack;
    uint32_t app_reset;

    app_stack = APP_STACK_POINTER;
    app_reset = APP_RESET_HANDLER;

    /*
     * Point vector table at application.
     */

    SCB_VTOR = APP_START_ADDRESS;

    /*
     * Set application's stack.
     */

    set_msp(app_stack);

    /*
     * Convert Reset_Handler address into function pointer.
     */

    void (*app_entry)(void);

    app_entry = (void (*)(void))app_reset;

    /*
     * Jump.
     */

    app_entry();

    /*
     * Should never return.
     */

    while (1)
    {
    }
}
