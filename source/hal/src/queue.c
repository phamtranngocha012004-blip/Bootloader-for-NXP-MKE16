/*
 * queue.c
 *
 *  Created on: 22 thg 5, 2024
 *      Author: ADMIN
 */

/*********************************************************************************
 * INCLUDE
 ********************************************************************************/

#include "..\..\hal\inc\queue.h"


uint8_t queue[4][255];

volatile uint8_t  queue_element = 0;
volatile uint8_t  size          = 0;
volatile uint8_t  queue_index   = 0;
volatile uint8_t  get_index     = 0;

/*********************************************************************************
 * FUNCTION
 ********************************************************************************/

void get_Frame (uint8_t  character)
{

     if (character == '\n')
     {
    	 queue[queue_index][size] = character;
    	 size = 0;
    	 queue_element++;
    	 if (queue_index == 3)
    	 {
    		 queue_index = 0;
    	 } else {
    		 queue_index++;
    	 }
     } else {
    	 queue[queue_index][size] = character;
    	 size++;
     }
}


uint8_t* get_current ()
{
	uint8_t* current = NULL;

	if (queue_element > 0)
	{
		current = &(queue[get_index][0]);
		queue_element--;
		if (get_index == 3)
		{
			get_index = 0;
		} else {
			get_index++;
		}
	} else {
		/* Do nothing */
	}
	if (queue_element >= 4)  /* If queue element >= 4, stop write into flash */
	{
		current = NULL;
	}
	return current;
}

void  get_Address_Data (uint8_t  frame[100], uint8_t  address[], uint8_t data[])
{
	uint8_t index  = 0;

    for (index = 0; index < number_element_of_address; index++)
	{
        address[index] = frame[index+4];
	}
	for (index = 0; index < number_element_of_data; index++)
	{
	    data[index] = frame[index+8];
	}
}


void convert_Char_to_HEX (uint8_t buffer[], uint8_t length)
{
	uint8_t index = 0;
	for (index = 0; index < length; index++)
	{
		if ((buffer[index] >= 'A') && buffer[index] <= 'F')
		{
			buffer[index] = buffer[index] - Char_To_Hex;
		} else {
			buffer[index] = buffer[index] - '0';
		}
	}
}

void init_queue (uint32_t baudrate)
{
	init_UART(baudrate);
	get_Character_UART(get_Frame);
}

/*********************************************************************************
 * END
 ********************************************************************************/
