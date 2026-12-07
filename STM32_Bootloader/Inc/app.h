/*
 * app.h
 *
 *  Created on: Oct 7, 2026
 *      Author: visha
 */

#ifndef APP_H_
#define APP_H_

#include <stdint.h>

#define APP_START_ADDRESS   0x08004000U
#define APP_END_ADDRESS     0x08010000U

int application_is_valid(void);

void jump_to_application(void);

#endif /* APP_H_ */
