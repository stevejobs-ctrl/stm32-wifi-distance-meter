// this file contains the algorithm for the alert system
//when distance is less than the critical distance for the demo ill use 5cm;
// the okay text under status turns to alert and blinks and and external led lights
#include "stm32f103xb.h"
#include "systeminit.h"
#include "ssd1306.h"

extern volatile uint32_t live_distance;
void blink_init(void)
{
	//WE WILL BE BLINKING B1 AS GPIOB HAS ALREADY BEEN ENABLED FOR THE TIMER PINS
	//WE WILL CALL DELAY FUNCTION TO SET THE ON AND OFF TIME

	//1. CONFIGURE B1 AS GENERAL PURSOSE PUSHPULL, OUTPUT MODE

	GPIOB->CRL &=~(GPIO_CRL_MODE1_Msk);
	GPIOB->CRL &=~(GPIO_CRL_CNF1_Msk);

	//2.SET THE PIN IN OUTPUT MODE

	GPIOB->CRL |=(0x3<<GPIO_CRL_MODE1_Pos);


}

void warning (void)
{
	if (live_distance< 5)
	{
		//change the okay to alert
		ssd1306_print_string(7, 0, "ALERT");

		//TURN ON THE OUTPUT BY WRITING 1 TO THE PIN
		GPIOB->BSRR = GPIO_BSRR_BS1;
		//STAY ON FOR HALF A SECOND
		delay(250);
		//TURN OFF THE OUTPUT REG
		GPIOB->BSRR = GPIO_BSRR_BR1;
		delay(250);

	}else
	{
		//TURN OFF THE OUTPUT REG
		GPIOB->BSRR = GPIO_BSRR_BR1;
		ssd1306_print_string(7, 0, "OKAY ");

	}
}









