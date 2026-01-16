/*
 * app.h
 *
 *  Created on: 23 thg 5, 2024
 *      Author: ADMIN
 */

#ifndef APP_INC_APP_H_
#define APP_INC_APP_H_

/*************************************************************************************************
 * INCLUDE
 ************************************************************************************************/

#include "MKE16Z4.h"

/*************************************************************************************************
 * VARIABLE AND DEFINE
 ************************************************************************************************/

#define GREEN_LED_PIN    (1 << 4)
#define RED_LED_PIN      (1 << 5);

#define RECORD_TYPE      '1'          /* Record type in SREC format */
#define TERMINATE_TYPE   '9'          /* Terminate in SREC format */

#define ENB_INTERUPT     (1 << 26)   /* Enable interrupt for  button */
#define SW3_PIN          (1 << 2)


/*************************************************************************************************
 * API
 ************************************************************************************************/

/*
 * brief......Set up for LED module
 */
void init_Led();

/*
 * brief......Set up button
 */
void init_Button ();

/*
 * brief......Turn on GREEN LED
 * param......None
 * retval.....None
 */
void turn_Green_Led ();

/* brief......Turn on RED LED
 * param......None
 * retval.....None
 */
void turn_Red_Led ();

#endif /* APP_INC_APP_H_ */

/*************************************************************************************************
 * END
 ************************************************************************************************/
