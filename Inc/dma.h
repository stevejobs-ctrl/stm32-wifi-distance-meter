

#ifndef DMA_H_
#define DMA_H_
#include <stddef.h>

void dmainit(void);
void dma_transfer(void);
const char* uint32_to_clean_str(uint32_t val, char *buf_out, size_t buf_size);

#endif
