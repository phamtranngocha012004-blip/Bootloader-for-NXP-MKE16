/*
 * srec.h
 *
 *  Created on: 14 thg 5, 2024
 *      Author: ADMIN
 */

#ifndef HAL_INC_SREC_H_
#define HAL_INC_SREC_H_

/******************************************************************************************
 * INCLUDE
 *****************************************************************************************/

#include "MKE16Z4.h"
#include "stddef.h"
/******************************************************************************************
 * VARIABLE AND DEFINE
 *****************************************************************************************/

#define   CHAR_TO_HEX_MASK       (55)


/* Status of check hex */
typedef enum {
	HEX_ERROR,
	HEX_TRUE,
} hex_check_enum_t;

/* Status of check start */
typedef enum {
	START_ERROR,
	START_TRUE,
}start_check_enum_t;

/* Status of check byte count */
typedef enum {
	BYTECOUNT_ERROR,
	BYTECOUNT_TRUE,
} bytecount_check_enum_t;

/* Status of check checksum */
typedef enum {
	CHECKSUM_ERROR,
    CHECKSUM_TRUE,
}checksum_check_enum_t;

/* Status of check frame */
typedef enum {
	FRAME_ERROR,
	FRAME_TRUE,
}frame_check_enum_t;

/******************************************************************************************
 * API
 *****************************************************************************************/


/*
 * brief........Convert heximal to decimal
 * param[in]....character_1: first hex character need convert
 * param[in]....character_2: first hex character need convert
 * retval.......Decimal after convert
 */
int convert_Hex_to_Dec (uint8_t character_1, uint8_t character_2);


/*
 * brief........Check start character in frame SREC
 * param[in]....frame: Address of frane SREC
 * param[in]....frame_size: number element in frame
 * retval.......Result after check
 */
start_check_enum_t check_Start (uint8_t frame[]);

/*
 * brief........Check Hex character in frame
 * param[in]....frame: Address of frane SREC
 * param[in]....frame_size: number element in frame
 * retval.......Result after check
 */
hex_check_enum_t check_Hex (uint8_t frame[]);

/*
 * brief........Check byte count in frame
 * param[in]....frame: Address of frane SREC
 * param[in]....frame_size: number element in frame
 * retval.......Result after check
 */
bytecount_check_enum_t check_Bytecount (uint8_t frame[]);


/*
 * brief........Check byte checksum in frame
 * param[in]....frame: Address of frane SREC
 * param[in]....frame_size: number element in frame
 * retval.......Result after check
 */
checksum_check_enum_t check_Checksum (uint8_t frame[]);
/*
 * brief........Check frame
 * param[in]....frame: Address of frane SREC
 * param[in]....frame_size: number element in frame
 * retval.......Result after check
 */
frame_check_enum_t check_frame (uint8_t frame[]);


#endif /* HAL_INC_SREC_H_ */

/*****************************************************************************************
 * END
 ****************************************************************************************/
