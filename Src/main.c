#include <stdint.h>
#include <stdbool.h>
#include "stm32f103xb.h"
#include "uartinit.h"
#include "circular_buffer.h"
#include "systeminit.h"
#include "printf.h"
#include "gpioint.h"
#include "ssd1306.h"
#include "timerinit.h"
#include "i2cinit.h"
#include "dma.h"
#include "alert.h"


extern uint32_t rising;
extern uint32_t falling;
volatile uint32_t live_distance = 0;
#define TIME        (((falling) - (rising)) & 0xFFFF)//THIS IS TO PREVENT NEGARIVE NUMBER WHEN THE DIFFERNCE IS NEGATIVE IE
                                                     //FALLING SMALLER THAN RISING
#define DISTANCE	(TIME/58)   //distance in cm

void PC13_LED_Init(void);
void PC13_LED_On(void);
bool ok_check(volatile Circular_buffer *cb, uint32_t timeout_loops);
void ESP_Send_Distance(uint32_t dist);

int main(void)
{
    SystemClock_Config();
    SysTick_Configuration();
    __enable_irq();

    uartinit();
    PC13_LED_Init();
    pinset();
    timerinit();
    i2cinit();
    dmainit();
    blink_init();

    ssd1306_init();
    ssd1306_clear_screen();
    ssd1306_print_string(0, 0, "SAFETY MESSAGE");
    ssd1306_print_string(1, 0, "______________");
    ssd1306_print_string(3, 0, "DISTANCE:");
    ssd1306_print_string(5, 0, "STATUS:");
    ssd1306_print_string(6, 0, "------");
    ssd1306_print_string(7, 0, "OKAY");

    extern volatile Circular_buffer rx_buffer;

    printf("ATE0\r\n");
    ok_check(&rx_buffer, 500000);

    printf("AT\r\n");
    ok_check(&rx_buffer, 500000);

    printf("AT+CWMODE=2\r\n");
    ok_check(&rx_buffer, 500000);

    printf("AT+CWSAP=\"ARUJO\",\"12345678\",5,3\r\n");
    ok_check(&rx_buffer, 1000000);

    printf("AT+CIPMUX=1\r\n");
    ok_check(&rx_buffer, 500000);

    printf("AT+CIPSERVER=1,80\r\n");
    ok_check(&rx_buffer, 500000);

    while(1)
    {
		TIM3->CNT = 0;
		TIM3->CR1 |= TIM_CR1_CEN;
		live_distance = DISTANCE;
		delay(60);
		dma_transfer();
		warning();
        ESP_Send_Distance(live_distance);
        for(volatile uint32_t i = 0; i < 2000000; i++);
    }
}

void PC13_LED_Init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;
    GPIOC->CRH &= ~(GPIO_CRH_CNF13 | GPIO_CRH_MODE13);
    GPIOC->CRH |= GPIO_CRH_MODE13_1;
    GPIOC->BSRR = GPIO_BSRR_BS13;
}

void PC13_LED_On(void)
{
    GPIOC->BSRR = GPIO_BSRR_BR13;
}

bool ok_check(volatile Circular_buffer *cb, uint32_t timeout_loops)
{
    uint8_t match_state = 0;
    uint8_t incoming_byte = 0;
    volatile uint32_t timeout = 0;

    while (timeout < timeout_loops)
    {
        if (buffer_read(cb, &incoming_byte))
        {
            timeout = 0;

            if (incoming_byte == 'O')
            {
                match_state = 1;
            }
            else if (match_state == 1 && incoming_byte == 'K')
            {
                PC13_LED_On();
                return true;
            }
            else
            {
                match_state = 0;
            }
        }
        else
        {
            timeout++;
        }
    }
    return false;
}

void ESP_Send_Distance(uint32_t dist)
{
	//DECLARE AN ARRAY TO HOLD THE STRING
    char data_string[24];

    //CONVERT THE UINT32 DISTANCE TO CHARACTER STING
    int data_length = snprintf(data_string, sizeof(data_string), "Dist: %u cm\n", dist);

    //TELL THE ESP THE SIZE OF THE INCOMING DATA
    printf("AT+CIPSEND=0,%d\r\n", data_length);

    //WAIT FOR A WHILE
    for(volatile uint32_t i = 0; i < 50000; i++);

    //SEND THE STRING TO ESP
    printf("%s", data_string);
}
