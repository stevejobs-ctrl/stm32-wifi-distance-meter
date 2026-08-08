// THIS IS AN IMPLEMENTATION FILE FOR THE CIRULAR BUFFER TO SEND AT COMMANDS TO ESP
//VIA UART
//IT IS USED TO PREVENT THE CPU FROM WAITING WHILE DATA IS BEING SHIFTED BY THE DR
//


#include "circular_buffer.h"

//1.WRITE TO THE BUFFER

void buffer_write(volatile Circular_buffer *cb, uint8_t data)
{
	//check if buffer is full
	if(((cb->head+1)&(BUFF_SIZE - 1)) == cb->tail)
	{
		return; //do nothing to avoid overwriting

	}
	//put data in the buffer
	cb->buffer[cb->head]= data;

	//increment or wrap around
	cb->head = ((cb->head+1)&(BUFF_SIZE - 1));

}

//2. READ FORM BUFFER
bool buffer_read(volatile Circular_buffer *cb, uint8_t *data)
{
    // 1. Check if empty using your function
	if(cb->tail == cb->head)
	{
		return false;//nothing to read
	}

    // 2. Extract the data safely via the pointer
    *data = cb->buffer[cb->tail];

    // 3. Move the tail pointer forward
    cb->tail = ((cb->tail + 1) & (BUFF_SIZE - 1));

    return true; // Clearly states: Data was read successfully!
}

