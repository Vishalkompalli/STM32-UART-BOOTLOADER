#include <stdint.h>
#include "flash.h"

/*
 * STM32F1 Flash interface
 *
 * FLASH registers:
 * Base = 0x40022000
 */

#define FLASH_BASE       0x40022000U

#define FLASH_ACR        (*(volatile uint32_t *)(FLASH_BASE + 0x00U))
#define FLASH_KEYR       (*(volatile uint32_t *)(FLASH_BASE + 0x04U))
#define FLASH_SR         (*(volatile uint32_t *)(FLASH_BASE + 0x0CU))
#define FLASH_CR         (*(volatile uint32_t *)(FLASH_BASE + 0x10U))
#define FLASH_AR         (*(volatile uint32_t *)(FLASH_BASE + 0x14U))

/* FLASH_SR bits */

#define FLASH_SR_BSY     (1U << 0)
#define FLASH_SR_PGERR   (1U << 2)
#define FLASH_SR_WRPRT   (1U << 4)
#define FLASH_SR_EOP     (1U << 5)

/* FLASH_CR bits */

#define FLASH_CR_PG      (1U << 0)
#define FLASH_CR_PER     (1U << 1)
#define FLASH_CR_MER     (1U << 2)
#define FLASH_CR_STRT    (1U << 6)
#define FLASH_CR_LOCK    (1U << 7)

/* Keys */

#define FLASH_KEY1       0x45670123U
#define FLASH_KEY2       0xCDEF89ABU

static void flash_wait(void)
{
    while (FLASH_SR & FLASH_SR_BSY)
    {
    }
}

void flash_unlock(void)
{
    if (FLASH_CR & FLASH_CR_LOCK)
    {
        FLASH_KEYR = FLASH_KEY1;
        FLASH_KEYR = FLASH_KEY2;
    }
}

void flash_lock(void)
{
    FLASH_CR |= FLASH_CR_LOCK;
}

int flash_erase_application(void)
{
    uint32_t address;
    uint32_t status;
    uint32_t offset;

    flash_unlock();
    flash_wait();

    // Clear previous status flags
    FLASH_SR = FLASH_SR_PGERR |
               FLASH_SR_WRPRT |
               FLASH_SR_EOP;

    // Erase all application pages
    for (address = APP_START_ADDRESS;
         address < APP_END_ADDRESS;
         address += 0x400U)
    {
        FLASH_CR |= FLASH_CR_PER;
        FLASH_AR = address;
        FLASH_CR |= FLASH_CR_STRT;

        flash_wait();

        status = FLASH_SR;

        FLASH_CR &= ~FLASH_CR_PER;

        if (status & (FLASH_SR_PGERR | FLASH_SR_WRPRT))
        {
            flash_lock();
            return -1;
        }

        FLASH_SR = FLASH_SR_EOP;
    }

    // Verify that the application region is erased
    for (offset = APP_START_ADDRESS;
         offset < APP_END_ADDRESS;
         offset += 2U)
    {
        if (*(volatile uint16_t *)offset != 0xFFFFU)
        {
            flash_lock();
            return -1;
        }
    }

    flash_lock();

    return 0;
}
int flash_program_halfword(uint32_t address, uint16_t data)
{
    flash_unlock();

    flash_wait();

    FLASH_CR |= FLASH_CR_PG;

    *(volatile uint16_t *)address = data;

    flash_wait();

    if (FLASH_SR & (FLASH_SR_PGERR | FLASH_SR_WRPRT))
    {
        FLASH_CR &= ~FLASH_CR_PG;
        flash_lock();
        return -1;
    }

    FLASH_CR &= ~FLASH_CR_PG;

    flash_lock();

    return 0;
}
