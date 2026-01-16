/*
 * srec.c
 *
 *  Created on: 14 thg 5, 2024
 *      Author: ADMIN
 */

/******************************************************************************************
 * INCLUDE
 *****************************************************************************************/

#include "MKE16Z4.h"
#include "..\..\hal\inc\srec.h"

/******************************************************************************************
 * VARIABLE
 *****************************************************************************************/



/******************************************************************************************
 * FUNCYION
 *****************************************************************************************/

/* Convert char character to HEX */
int convert_Hex_to_Dec (uint8_t character_1, uint8_t character_2)
{
	uint8_t decimal = 0;
	if ((character_1 >= 'A') && ( character_1 <= 'F'))
	{
		character_1 = character_1 - CHAR_TO_HEX_MASK;

	} else {
		character_1 = character_1 - '0';
	}
	if ((character_2 >= 'A') && ( character_2 <= 'F'))
	{
		character_2 = character_2 - CHAR_TO_HEX_MASK;

	} else {
		character_2 = character_2 - '0';
	}
	decimal = (uint8_t)(character_1 << 4) | (character_2);

	return decimal;
}


start_check_enum_t check_Start (uint8_t frame[])
{
	start_check_enum_t  check = START_ERROR;
	if (frame != NULL)
	{
		if (frame[0] == 'S')         /* Check start character */
		{
			check = START_TRUE;
		} else {
			/* Do nothing */
		}
	} else {
		/* Do nothing */
	}
	return check;
}


hex_check_enum_t check_Hex (uint8_t frame[])
{
	hex_check_enum_t check = HEX_ERROR;                            /* Status */
	uint8_t          index = 1;                                    /* Use of 'for' loop */

	while (frame[index] != '\r')                                   /* Check the character brought to the beginning of the line */
	{
		if ((frame[index] >= '0') && (frame[index] <= '9'))        /* Check HEX character */
		{
			check = HEX_TRUE;
		} else if ((frame[index] >= 'A') && (frame[index] <= 'F')) /* Check HEX character */
		{
			check = HEX_TRUE;
		} else {
			check = HEX_ERROR;
			frame[index + 1] = '\r';                               /* condition to exit the loop */
		}
		index++;
	}
	return check;
}

bytecount_check_enum_t check_Bytecount (uint8_t frame[])
{
	uint8_t                index      = 0;                         /* Use of 'for' loop */
	uint8_t                byte_count = 0;                         /* Number byte of address, data, and checksum */
	uint8_t                temp       = 0;                         /* Temporary variable to store the value of byte count */
	bytecount_check_enum_t check      = BYTECOUNT_ERROR;           /* Status variable */

	byte_count = convert_Hex_to_Dec(frame[2], frame[3]);           /* Convert 1 byte bytecount to decimal */

	for (index = 4; index < 100; index++)                          /* Calculate the number of bytes */
	{
		if (frame[index] == '\r')
		{
			index = 100;
		} else {
			temp++;
		}
	}
    temp = temp / 2;

	if (byte_count == temp)
	{
		check = BYTECOUNT_TRUE;
	} else {
		/* Do nothing */
	}
	return check;
}

checksum_check_enum_t check_Checksum (uint8_t frame[])
{
	uint8_t               index          = 0;                    /* Use of ' for' loop */
	uint8_t               sum            = 0;                    /* Total byte ò frame */
	uint8_t               number_element = 0;                    /* Number element in frame */
	uint16_t              total          = 0;                    /* Temporary variable to store the value of checksum */
	checksum_check_enum_t check          = CHECKSUM_ERROR;

	for (index = 0; index < 100; index++)                        /* Calculate the number of elements in the frame */
	{
		if (frame[index] == '\r')
		{
			index = 100;
		} else {
			number_element++;
		}
	}

	sum = convert_Hex_to_Dec(frame[number_element - 2], frame[number_element - 1]);

	/* Format to calculate the check sum */
	for (index = 2; index < number_element - 2; index = index + 2)
	{
		total = total + convert_Hex_to_Dec(frame[index], frame[index + 1]);
	}

	/* Get the complement and compare with check sum in frame */
	total = (~total) & 0xFF;
	if (total == sum)
	{
		check = CHECKSUM_TRUE;
	} else {
		/* Do nothing */
	}
	return check;
}

/* Check structure of frame */
frame_check_enum_t check_frame (uint8_t frame[])
{
    frame_check_enum_t check = FRAME_ERROR;
    if ((check_Start(frame) == START_TRUE)
    		&& (check_Hex(frame) == HEX_TRUE)
    	    && (check_Bytecount(frame) == BYTECOUNT_TRUE)
			&& (check_Checksum(frame) == CHECKSUM_TRUE))
    {
    	check = FRAME_TRUE; /* True if Hex, start, checksum, and byte count true */
    } else {
    	/* do nothing */
    }
    return check;
}

/*****************************************************************************************
 * END
 *****************************************************************************************/
