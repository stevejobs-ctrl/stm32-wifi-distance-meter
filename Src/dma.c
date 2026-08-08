
//THIS FILE CONTAINS CONFIGURATION FOR DMA TRASFER
//THAT IS COPIED FROM MEMORY TO USART DR
/*
 * Channel configuration procedure
The following sequence should be followed to configure a DMA channelx (where x is the
channel number).
1.Set the peripheral register address in the DMA_CPARx register. The data will be
moved from/ to this address to/ from the memory after the peripheral event.
2.Set the memory address in the DMA_CMARx register. The data will be written to or
read from this memory after the peripheral event.
3.Configure the total number of data to be transferred in the DMA_CNDTRx register.
After each peripheral event, this value will be decremented.
4.Configure the channel priority using the PL[1:0] bits in the DMA_CCRx register
5.Configure data transfer direction, circular mode, peripheral & memory incremented
mode, peripheral & memory data size, and interrupt after half and/or full transfer in the
DMA_CCRx register
6.Activate the channel by setting the ENABLE bit in the DMA_CCRx register.
 */
#include "stm32f103xb.h"
#include "dma.h"
#include "ssd1306.h"
#include <stddef.h>

extern volatile uint32_t live_distance;
char raw_buffer[11];

const char* uint32_to_clean_str(uint32_t val, char *buf_out, size_t buf_size)
{
    // CREATE A BUFFER TOR THE CONVERSION
    if (buf_size < 11) return "";

    size_t idx = buf_size - 1;
    buf_out[idx] = '\0'; // Set the null terminator at the very end

    // Handle the special case where the value is exactly 0
    if (val == 0)
    {
        buf_out[--idx] = '0';
        return &buf_out[idx];
    }

    // Extract digits backward
    while (val > 0 && idx > 0)
    {
        buf_out[--idx] = (val % 10) + '0';
        val /= 10;
    }

    // Returns a pointer directly to the first valid digit character
    return &buf_out[idx];
}




void dmainit(void)
{
	//ENABLE CLOCK FOR DMA CHANNEL1
	RCC->AHBENR |=RCC_AHBENR_DMA1EN;

	//SET PERIPHERAL REG ADDRESS
	DMA1_Channel6->CPAR = (uint32_t)&I2C1->DR;

	//SET MEMORY ADDRESSS
	DMA1_Channel6->CMAR =  (uint32_t)raw_buffer;

	//SET THE TOTAL NUMBER OF DATA TO BE TRANSFERED IE 4 BYTES
	DMA1_Channel6->CNDTR = 4;

	//configure priority as high
	DMA1_Channel6->CCR &=~(DMA_CCR_PL_Msk);
	DMA1_Channel6->CCR |=(2<<DMA_CCR_PL_Pos);

	//CONFIGURE MEMORY INCREMENT
	DMA1_Channel6->CCR |= DMA_CCR_MINC;

	//CONFIGURE TRANSFER DIRECTION MEMORY TO PERIPHERAL
	DMA1_Channel6->CCR |= DMA_CCR_DIR;

	//MEMORY SIZE 8 BIT 10
	DMA1_Channel6->CCR &=~(DMA_CCR_MSIZE_Msk);

	//PERIPHERAL SIZE 8 BIT 00
	DMA1_Channel6->CCR &=~(DMA_CCR_PSIZE_Msk);

	//ENABLE TRANSFER COMPLETE INTERRUPT FOR DISABLING I2C DMA REQ
	DMA1_Channel6->CCR |=DMA_CCR_TCIE;

	//KEEP  CHANNEL DISABLED
	DMA1_Channel6->CCR &=~DMA_CCR_EN;


}

void dma_transfer(void)
{
    char local_buf[11];
    char padded[5];   // 4 chars + null — covers up to 3-digit distances with 1 trailing space

    const char *clean_str = uint32_to_clean_str(live_distance, local_buf, sizeof(local_buf));

    int i = 0;
    while (clean_str[i] != '\0' && i < 4) { padded[i] = clean_str[i]; i++; }
    while (i < 4) { padded[i++] = ' '; }
    padded[4] = '\0';

    ssd1306_print_string(3, 75, padded);
    ssd1306_print_string(3, 100, "CM");
}
void DMA1_Channel6_IRQHandler ()
{
    // Check if Transfer Complete Interrupt Flag is set
    if (DMA1->ISR & DMA_ISR_TCIF6)
    {
        // Clear the interrupt flag
        DMA1->IFCR |= DMA_IFCR_CTCIF6;

        // Disable DMA channel after transmission completes
        DMA1_Channel6->CCR &= ~DMA_CCR_EN;

        // Disable I2C DMA hardware requests
        I2C1->CR2 &= ~I2C_CR2_DMAEN;

        // Generate I2C STOP condition to free the bus
        I2C1->CR1 |= I2C_CR1_STOP;
    }

}
