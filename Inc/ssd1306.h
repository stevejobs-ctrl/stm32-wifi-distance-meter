#ifndef SSD1306_H_
#define SSD1306_H_

#include <stdint.h>

// ========================================================
// 1. FUNCTION PROTOTYPES
// ========================================================
void ssd1306_init(void);
void ssd1306_set_cursor(uint8_t page, uint8_t column);
void ssd1306_print_char(uint8_t page, uint8_t column, char c);
void ssd1306_clear_screen(void);
void ssd1306_print_string(uint8_t page, uint8_t column, const char *str);
void start_i2c(uint8_t instruction);
void end_i2c(void);


// ========================================================
// 2. FUNADAMENTAL COMMANDS & I2C REGISTERS
// ========================================================
#define SSD1306_I2C_ADDR                0x78

#define SSD1306_CONTROL_BYTE_CMD        0x00
#define SSD1306_CONTROL_BYTE_DATA       0x40

#define SSD1306_SET_CONTRAST            0x81
#define SSD1306_DISPLAY_RAM             0xA4
#define SSD1306_DISPLAY_ALLON           0xA5
#define SSD1306_NORMAL_DISPLAY          0xA6
#define SSD1306_INVERSE_DISPLAY         0xA7
#define SSD1306_DISPLAY_OFF             0xAE
#define SSD1306_DISPLAY_ON              0xAF

#define SSD1306_SET_MEMORY_MODE         0x20
#define SSD1306_MEMORY_MODE_HORIZ       0x00
#define SSD1306_MEMORY_MODE_VERT        0x01
#define SSD1306_MEMORY_MODE_PAGE        0x02
#define SSD1306_SET_COLUMN_ADDR         0x21
#define SSD1306_SET_PAGE_ADDR           0x22

#define SSD1306_SET_START_LINE_0        0x40
#define SSD1306_SET_SEG_REMAP_0         0xA0
#define SSD1306_SET_SEG_REMAP_127       0xA1
#define SSD1306_SET_MULTIPLEX           0xA8
#define SSD1306_SET_COM_SCAN_INC        0xC0
#define SSD1306_SET_COM_SCAN_DEC        0xC8
#define SSD1306_SET_DISPLAY_OFFSET      0xD3
#define SSD1306_SET_COM_PINS            0xDA

#define SSD1306_SET_DISPLAY_CLK_DIV     0xD5
#define SSD1306_SET_PRECHARGE           0xD9
#define SSD1306_SET_VCOM_DESELECT       0xDB
#define SSD1306_NOP                     0xE3

#define SSD1306_CHARGE_PUMP             0x8D
#define SSD1306_CHARGE_PUMP_DISABLE    0x10
#define SSD1306_CHARGE_PUMP_ENABLE     0x14

#define SSD1306_RIGHT_HORIZ_SCROLL      0x26
#define SSD1306_LEFT_HORIZ_SCROLL       0x27
#define SSD1306_VERT_AND_RIGHT_SCROLL   0x29







#endif /* SSD1306_H_ */
