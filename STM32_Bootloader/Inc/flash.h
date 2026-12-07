/*
 * flash.h
 *
 *  Created on: Sep 30, 2026
 *      Author: visha
 */

#ifndef FLASH_H_
#define FLASH_H_
#include <stdint.h>

#define APP_START_ADDRESS 0x08004000U
#define APP_END_ADDRESS 0x08010000U

void flash_unlock(void);
void flash_lock(void);

int flash_erase_application(void);
int flash_program_halfword(uint32_t address, uint16_t data);


#endif /* FLASH_H_ */
