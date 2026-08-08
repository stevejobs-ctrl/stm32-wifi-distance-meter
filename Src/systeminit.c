#include "systeminit.h"
#include "stm32f103xb.h"

 volatile uint32_t ms_ticks = 0;

   void SystemClock_Config(void)
    {
        RCC->CR &=~RCC_CR_HSEBYP;
        RCC->CR |=RCC_CR_HSEON;//SELECT EXTERNAL CRYSTAL AS CLOCK SOURCE
        while(!(RCC->CR & RCC_CR_HSERDY));//WAIT FOR CRYSTAL TO STABILIZE
        FLASH->ACR |=FLASH_ACR_PRFTBE;//ENABLE PRE FETCH BUFFER
        FLASH->ACR |=FLASH_ACR_LATENCY_2;//INCLUDE LATENCY
        RCC->CFGR =0;//CLEAR THE ENTIRE CFGR REGISTER
        RCC->CFGR |=RCC_CFGR_PLLSRC; //SELECT THE HSE AS PLL SOURCE
        RCC->CFGR |=(0x4<<RCC_CFGR_PPRE1_Pos);//SET THE APB1 TO 36MHZ BY DIV BY 2
        RCC->CFGR |=(0x2<<RCC_CFGR_ADCPRE_Pos);//DIVIDE BY 6 TO GET 12MNZ AS ADC CLOCK
        RCC->CFGR |=(0x7<<RCC_CFGR_PLLMULL_Pos);//SET MULTIPLIER AS 9
        RCC->CR |=RCC_CR_PLLON;//TURN ON PLL
        while(!(RCC->CR & RCC_CR_PLLRDY));
        RCC->CFGR |=(0x2<<RCC_CFGR_SW_Pos);//SWITCH THE PLL TO BE SYSTEM CLOCK SOURCE
        while((RCC->CFGR & RCC_CFGR_SWS) !=RCC_CFGR_SWS_PLL);//WAIT TILL PLL HAS BEEN SET AS THE SYSTEM SOURCE


    }
   void SysTick_Configuration(void)
   {
       SysTick->CTRL =0;//disable the timer
       SysTick->LOAD = 71999;//SET RELOAD VALUE
       SysTick->VAL =0;//CLEAR VAL REGISTER
       SysTick->CTRL |=(1<<SysTick_CTRL_CLKSOURCE_Pos);
       SysTick->CTRL |=(1<<SysTick_CTRL_TICKINT_Pos);
       SysTick->CTRL |=(1<<SysTick_CTRL_ENABLE_Pos);

   }
   void SysTick_Handler(void)
   {
	   ms_ticks ++;

   }
   uint32_t get_ticks(void)
   {
	   return ms_ticks;
   }
   void delay(uint32_t ms)
   {
	   uint32_t start_ticks = get_ticks();
       while((get_ticks() - start_ticks)<ms);

   }

