/*
 * queue.h
 *
 *  Created on: 22 thg 5, 2024
 *      Author: ADMIN
 */

#ifndef HAL_INC_QUEUE_H_
#define HAL_INC_QUEUE_H_

/*******************************************************************************************
 * INCLUDE
 ******************************************************************************************/

#include "MKE16Z4.h"
#include "stddef.h"
#include "..\..\driver\inc\uart.h"

/*******************************************************************************************
 * DEFINE AND VARIABLE
 ******************************************************************************************/

#define  number_element_of_address    4
#define  number_element_of_data       32

#define  Char_To_Hex                  55

/*******************************************************************************************
 * API
 ******************************************************************************************/
void init_queue (uint32_t baudrate);

/*
 * brief......Get character and write into frame
 * param[in]..character: Character get
 * retval.....None
 */
void get_Frame (uint8_t  character);

/*
 * brief......Get frame from queue
 * param......None
 * retval.....Address of frame from queue
 */
uint8_t* get_current ();

/*
 * brief......Get address and data from frame
 * param[in]..frame: frame HEX get from queue
 * param[i/o].address: address from queue is written it
 * param[i/o].data: data from queue is written it
 * retval.....None
 */
void  get_Address_Data (uint8_t  frame[100], uint8_t  address[], uint8_t data[]);

/*
 * brief......Convert char character to HEX
 * param[in]..frame: frame need to convert to HEX
 * param[in]..length: number element of frame
 * retval.....None
 */
void convert_Char_to_HEX (uint8_t buffer[], uint8_t length);



#endif /* HAL_INC_QUEUE_H_ */

/*******************************************************************************************
 * END
 ******************************************************************************************/
