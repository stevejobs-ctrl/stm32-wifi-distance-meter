
#ifndef CIRCULAR_BUFFER_H_
#define CIRCULAR_BUFFER_H_
#include <stdint.h>
#include <stdbool.h>
#define BUFF_SIZE  64

//CIRCULAR BUFFER STRUCTURE FOR TRANSMISSION AND RECEPTION
typedef struct
{
	uint8_t buffer[BUFF_SIZE];
	volatile uint8_t head;             //POINTS TO WHERE TO WRITE NEXT
	volatile uint8_t tail;			  //POINTS TO WHERE TO READ FROM NEXT


}Circular_buffer;

bool buffer_read(volatile Circular_buffer *cb, uint8_t *data);
void buffer_write(volatile Circular_buffer *cb, uint8_t data);




#endif /* CIRCULAR_BUFFER_H_ */
