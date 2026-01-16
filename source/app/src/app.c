/*
 * app.c
 *
 *  Created on: 23 thg 5, 2024
 *      Author: ADMIN
 */


/*************************************************************************************************
 * INCLUDE
 ************************************************************************************************/

#include "..\..\app\inc\app.h"

/*************************************************************************************************
 * FUNCTION
 ************************************************************************************************/

void init_Led()
{
    /* Enable Clock for PORTB */
    PCC->CLKCFG[PCC_PORTB_INDEX] |= PCC_CLKCFG_CGC(1);

    /* Setup PINB4 and PIN 5 as GPIO */
    PORTB->PCR[4] |= PORT_PCR_MUX(1);
    PORTB->PCR[5] |= PORT_PCR_MUX(1);
    /* Setup  PINB4 and PIN5 as Output Mode */
    FGPIOB->PDDR |= GREEN_LED_PIN;
    FGPIOB->PDDR |= RED_LED_PIN;
    /* Set default value for PINB4 = HIGH and PIN5 is High */
    FGPIOB->PDOR |= GREEN_LED_PIN;
    FGPIOB->PDOR |= RED_LED_PIN;
}

void init_Button ()
{
	/* Enable Clock for PORTD */
	PCC->CLKCFG[PCC_PORTD_INDEX] |= PCC_CLKCFG_CGC(1);
	/* Setup PIND2 as GPIO */
	PORTD->PCR[2] |= PORT_PCR_MUX(1);
	/* Set up PIND2 as output */
	GPIOD->PDDR &= ~(SW3_PIN);
}

void turn_Green_Led ()
{
	FGPIOB->PDOR |= RED_LED_PIN;
	FGPIOB->PTOR |= GREEN_LED_PIN;
}

void turn_Red_Led ()
{
	FGPIOB->PDOR |= GREEN_LED_PIN;
	FGPIOB->PTOR |= RED_LED_PIN;
}



/**********************************************************************************************
 * END
 *********************************************************************************************/
