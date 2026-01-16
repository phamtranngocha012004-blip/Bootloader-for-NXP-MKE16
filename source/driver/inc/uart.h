/*
 * uart.h
 *
 *  Created on: 21 thg 5, 2024
 *      Author: ADMIN
 */

#ifndef DRIVER_INC_UART_H_
#define DRIVER_INC_UART_H_

/******************************************************************************************
 * INCLUDE
 *****************************************************************************************/

#include "MKE16Z4.h"
#include "stddef.h"

/******************************************************************************************
 * VARIABLE
 *****************************************************************************************/
typedef void (* call_back)(uint8_t character);

/******************************************************************************************
 * API
 *****************************************************************************************/
/*
 * brief......Send character through UART
 * param[in]..ch: Character need send
 * retval.....None
 */
void send_character(uint8_t ch);

/* brief......Send many character
 * param[in]..data[]: Address of data need send
 * param[in]..length: Number element in data
 * retval.....None
 */
void send_data (char data[], uint8_t  length);

/*
 * brief......Call back function will be call
 * param[in]..func: Function is called
 * retval.....None
 */
void get_Character_UART (call_back func);

/*
 * brief......Set up for module UART
 */
void init_UART();


/*
 * brief......Set baudrate
 * param[in]..baudrate: Baudratte need set
 * retval.....None
 */
void set_Baudrate (uint32_t baudrate);


#endif /* DRIVER_INC_UART_H_ */

/******************************************************************************************
 * END
 *****************************************************************************************/
