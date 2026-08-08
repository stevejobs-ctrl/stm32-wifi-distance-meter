/*Procedure:
 * ENABLE CLOCK FOR UART,GPIO AND AFIO
 * CONFIGURE GPIO PINS A9 TX A10 RX
 *
1.Enable the USART by writing the UE bit in USART_CR1 register to 1.
2.Program the M bit in USART_CR1 to define the word length.
3.Program the number of stop bits in USART_CR2.
4.Select DMA enable (DMAR) in USART_CR3 if multibuffer communication is to take
place. Configure the DMA register as explained in multibuffer communication. STEP 3
5.Select the desired baud rate using the baud rate register USART_BRR
6.Set the RE

*/

#include "stm32f103xb.h"
#include "circular_buffer.h"
volatile Circular_buffer tx_buffer = {
    .head = 0,
    .tail = 0,
};
volatile Circular_buffer rx_buffer = {
    .head = 0,
    .tail = 0,
};


void uartinit(void)
{
	//ENABLE CLOCKS
	RCC->APB2ENR |=(RCC_APB2ENR_IOPAEN | RCC_APB2ENR_USART1EN | RCC_APB2ENR_AFIOEN);

	//CONFIGURE PINS
	GPIOA->CRH &=~(GPIO_CRH_MODE9_Msk
			| GPIO_CRH_CNF9_Msk
			| GPIO_CRH_MODE10_Msk
			| GPIO_CRH_CNF10_Msk );

	// CONFIGURE A9 (TX): Alternate Function Output Push-Pull, Max Speed 50MHz
	// CNF9 needs to be '10' -> Select bit 1 (CNF9_1)
	// MODE9 needs to be '11' -> Select both bit 0 and bit 1 (MODE9_0 and MODE9_1)
	GPIOA->CRH |= (GPIO_CRH_CNF9_1 | GPIO_CRH_MODE9_1 | GPIO_CRH_MODE9_0);

	// CONFIGURE A10 (RX): Floating Input
	// CNF10 needs to be '01' -> Select bit 0 (CNF10_0)
	// MODE10 needs to be '00' -> Input mode (already zeroed by clear mask, but good to show intent)
	GPIOA->CRH |= (GPIO_CRH_CNF10_0);

	//PERIPHERAL CONFIGURATIONS
	//1. ENABLE THE PERIPHERAL
	USART1->CR1 |= USART_CR1_UE;

	//2. SET FRAME AS 8BIT
	USART1->CR1 &=~(USART_CR1_M_Msk);

	//3.SET 1 STOP BIT
	USART1->CR2 &=~(USART_CR2_STOP_Msk);

	//SET BAUDRATE
	USART1->BRR =0x271;

	// Enable the RX Not Empty interrupt i
		USART1->CR1 |= USART_CR1_RXNEIE;
	//ENABLE RX AND TX
	USART1->CR1 |=(USART_CR1_RE | USART_CR1_TE );

	NVIC_EnableIRQ(USART1_IRQn);
}

void USART1_IRQHandler(void)
{
    // CHECK IF TXE (TRANSMIT DATA REGISTER EMPTY) CAUSED THE INTERRUPT
    // Also verify that the software actually intended to listen to it (TXEIE is active)
    if ((USART1->SR & USART_SR_TXE) && (USART1->CR1 & USART_CR1_TXEIE))
    {
        uint8_t tx_byte;

        // Use the bool return value to check if there is data left to read
        if (buffer_read(&tx_buffer, &tx_byte))
        {
            // Data found! Write to DR. This action automatically clears the hardware TXE flag.
            USART1->DR = tx_byte;
        }
        else
        {
            // Buffer is empty! Disable the TXEIE interrupt to prevent an infinite hardware interrupt storm.
            USART1->CR1 &= ~(USART_CR1_TXEIE);
        }
    }

    // CHECK IF RXNE (RECEIVE DATA REGISTER NOT EMPTY) CAUSED THE INTERRUPT
    if (USART1->SR & USART_SR_RXNE)
    {
        // Read the hardware data register directly.
        // This read action automatically clears the hardware RXNE flag.
        uint8_t rx_byte = (uint8_t)(USART1->DR & 0xFF);

        // Put the data into your reception software buffer
        buffer_write(&rx_buffer, rx_byte);
    }
}

void _putchar(char character)
{
    buffer_write(&tx_buffer, (uint8_t)character);

    // Enable the hardware interrupt so the MCU automatically starts sending
    // the characters out of the TX pin in the background
    USART1->CR1 |= USART_CR1_TXEIE;

}

