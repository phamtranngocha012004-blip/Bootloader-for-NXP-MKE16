/*
 * uart.c
 *
 *  Created on: 21 thg 5, 2024
 *      Author: ADMIN
 */

/******************************************************************************************
 * INCLUDE
 *****************************************************************************************/

#include "MKE16Z4.h"

#include "..\..\driver\inc\uart.h"


volatile uint8_t  temp = 0;
volatile call_back  g_function;

/******************************************************************************************
 * FUNCTION
 *****************************************************************************************/

void LPUART0_IRQHandler(void)
{
	temp = LPUART0->DATA & 0xFF;
	g_function(temp);
}

void get_Character_UART (call_back func)
{
	if (func != NULL)
	{
		g_function = func;
	}
}


void send_character(uint8_t ch)
{
	// Check TDRE flag
	while (((LPUART0->STAT >> 23) & 0x01) == 0);
    LPUART0->DATA = (LPUART0->DATA & ~0xFF) | (ch & 0xFF);
}


void send_data (char data[], uint8_t  length)
{
	int index = 0;
	for (index = 0; index < length; index++)
	{
		send_character((char)(data[index]));
	}
}

void init_UART(uint32_t baudrate)
{
	/* Config choose clock for UART SYNC --> FAST IRC */

    PCC->CLKCFG[PCC_LPUART0_INDEX] |= 3 << 24;
    PCC->CLKCFG[PCC_LPUART0_INDEX] &= ~(1 << 26);
	/* Enable clock for LPUART0 register */
	PCC->CLKCFG[PCC_LPUART0_INDEX] |= 1 << 30;
    /* Enable FIRCDIV2 */
    SCG->FIRCDIV |= 1 << 8;
    SCG->FIRCDIV &= ~(3 << 9);
    /* Set baudrate */
    set_Baudrate(baudrate);
     /*Config 8 bit data
       Choose 7-9 bit via M10 */
    LPUART0->BAUD &= ~(1 << 29);
    LPUART0->CTRL &= ~(1 << 11); // M7
    LPUART0->CTRL &= ~(1 << 4); // M
    /* No parity */
    LPUART0->CTRL &= ~(1 << 1);
    /* 1 bit stop */
    LPUART0->BAUD &= ~(1 << 13);
    /* Config PTB0-PTB1 as UART0
      Enable clock for port B */
    PCC->CLKCFG[PCC_PORTB_INDEX] |= 1 << 30;
    /* Config PTB0 as UART0_RX with ALT2 */
    PORTB->PCR[0] = (PORTB->PCR[0] & ~PORT_PCR_MUX_MASK) | PORT_PCR_MUX(2);
    /* Config PTB1 as UART0_TX with ALT2 */
    PORTB->PCR[1] |= PORT_PCR_MUX(2);
    /* Enable Transmit UART */
    LPUART0->CTRL |= 1 << 19;
    /* Enable Receive UART */
    LPUART0->CTRL |= 1 << 18;  // RE
    LPUART0->CTRL |= 1 << 21;  // RIE
    /* Enable the interrupt for UART */
    NVIC_EnableIRQ(LPUART0_IRQn);

}

void set_Baudrate (uint32_t baudrate)
{
	switch (baudrate)
	{
	    case 9600:
	    	LPUART0->BAUD = (LPUART0->BAUD & ~(0x1FFF)) | (156 & 0x1FFF);
	    	LPUART0->BAUD = (LPUART0->BAUD & ~(0x1F << 24)) | (31 << 24);
	    	break;
	    case 14400:
	    	LPUART0->BAUD = (LPUART0->BAUD & ~(0x1FFF)) | (111 & 0x1FFF);
	    	LPUART0->BAUD = (LPUART0->BAUD & ~(0x1F << 24)) | (29 << 24);
	    	break;
	    default:
	    	break;
	}
}

/******************************************************************************************
 * END
 *****************************************************************************************/



