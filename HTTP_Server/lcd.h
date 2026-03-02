
#ifndef LCD_H
#define LCD_H
#include <stdint.h>
#include <stddef.h> 
#include <string.h>
#include "Driver_SPI.h"
#include "main.h"          
#include "RTE_Device.h"


void initPines_GPIOs(void);
void LCD_reset(void);
void LCD_wr_data(unsigned char data); //FUNCION QUE ESCRIBE UN DATO EN EL LCD
void LCD_wr_cmd(unsigned char cmd); //FUNCION QUE ESCRIBE UN COMANDO EN EL LCD
void LCD_init(void);
void LCD_update(void);
void pintar_cuadrado_8x8(void);
void pintar_letra_A(void);

void symbolToLocalBuffer_L1(uint8_t symbol);
void symbolToLocalBuffer_L2(uint8_t symbol);
void symbolToLocalBuffer(uint8_t line, uint8_t symbol);

void linea_valor1(void);
void linea_valor2(void);

void writeToLCD( char datosline1[32], char datosline2[32]);


#endif /* LCD_H */
