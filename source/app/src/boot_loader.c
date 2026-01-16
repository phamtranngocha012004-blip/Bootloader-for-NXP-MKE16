

/* Hold SW3 and press reset to run boot */


/******************************************************************************************
 * INCLUDE
 *****************************************************************************************/

#include "MKE16Z4.h"
#include "..\..\hal\inc\srec.h"
#include "..\..\driver\inc\flash.h"
#include "..\..\driver\inc\uart.h"
#include "..\..\hal\inc\queue.h"
#include "..\..\app\inc\app.h"

/*****************************************************************************************
 * VARIABLE
 ****************************************************************************************/

/* Status to run application or boot */
typedef enum {
	BOOT,
	APP,
}option;


typedef void (*callback_t)(void);
callback_t   reset = NULL;
option       state = APP;


/*****************************************************************************************
 * API
 ****************************************************************************************/

/*
 * brief......Run application
 * param......None
 * retval.....None
 */
void jump_Application ();

/*****************************************************************************************
 * FUNCTION
 ****************************************************************************************/

void jump_Application ()
{
     __disable_irq();
     SCB->VTOR = (uint32_t)(0x8000);     /* Move Vector Table Offset Register to address 0x8000 */
     __set_MSP(*(uint32_t*)(0x8000));    /* Move Main Stack Pointer to address 0x8000 */
     reset = (callback_t)*(uint32_t*)(0x8004);
     reset();
}


/*****************************************************************************************
 * MAIN
 ****************************************************************************************/

int main()
{
	uint8_t                address[4];                /* Address raw get from frame */
	uint8_t                data[32];                  /* Data raw get from frame */
    uint8_t                index       = 0;
	uint32_t               f_address   = 0;           /* Address write into flash */
	uint8_t                f_data[4];                 /* Data write into flash */
    uint8_t                status      = 0;
	uint8_t*               frame_srec  = NULL;        /* Frame is get from queue */
	frame_check_enum_t     frame_check = FRAME_ERROR; /* Status variable to check structure of frame */

    /* Set baudrate at function init_queue */
	/* Baudrate set at 9600 or 14400 */
    init_queue(9600);
    init_Led();
    init_Button();


    if((GPIOD->PDIR & (SW3_PIN)) == 0)   /* Hold SW3 button and press reset button to run boot */
    {
        state  = BOOT;
    }

    if (state == BOOT)
    {
    	turn_Red_Led();
		Erase_Multi_Sector(0x8000,31);                   /* Erase sector starting from address 0x8000 */
		while (frame_srec[1] != TERMINATE_TYPE)            /* Check stop get data */
		{
			frame_srec = get_current();

			if (frame_srec != NULL)
			{
				frame_check = check_frame(frame_srec);
				if (frame_check == FRAME_TRUE)                           /* Check the structure of frame */
				{
					status = 1;
					turn_Red_Led();                        /* Turn on RED led when boot working */
					if ((frame_srec[1] == RECORD_TYPE) /*&& (frame_srec[2] == '1')*/)
					{
						get_Address_Data(frame_srec, address, data);     /* Get address and data from frame */
						convert_Char_to_HEX(address, number_element_of_address);
						f_address = (uint32_t)((address[0] << 12) | (address[1] << 8) | (address[2] << 4) | address[3]) | 0x00000000;
						convert_Char_to_HEX(data, number_element_of_data);

						for (index = 0; index < number_element_of_data; index  = index + 8)
						{
							f_data[0] = (data[index] << 4) | data[index + 1];
							f_data[1] = (data[index + 2] << 4) | data[index + 3];
							f_data[2] = (data[index + 4] << 4) | data[index + 5];
							f_data[3] = (data[index + 6] << 4) | data[index + 7];

							Program_LongWord_8B(f_address, f_data);     /* Write address and data in flash */
							f_address = f_address + 4;
						}
					}
				} else {
					status = 0;
					frame_srec[1] = TERMINATE_TYPE;        /* If frame's structure is incorrect, stop write into flash */
				}
			} else {
				/* Do nothing */
			}
		}
		if (status == 1)   /* If complete boot, turn on green led and display into screen */
		{
		    turn_Green_Led(); /* Turn on green led when boot complete */

		    send_data("Complete bootloader\r\n", sizeof("Complete bootloader\r\n") - 1);
		    send_data("Press reset to run application\r\n", sizeof("Press reset to run application\r\n") - 1);
		} else {
		    send_data("UPDATE FAIL!", sizeof("UPDATE FAIL!") - 1);
	    }
    } else {
    	if (Read_FlashAddress(0x8000) != 0xFFFFFFFF)     /* If address 0x8000 empty, don't jump to application */
    	{
    	    jump_Application();
    	} else {                 /* Display on screen update new code */
    		send_data("Hold SW3 and press reset to boot new code\r\n", sizeof("Hold SW3 and press reset to boot new code\r\n") - 1);
    	}
    }
	return 0;
}

/*****************************************************************************************
 * END
 ****************************************************************************************/

