
#include "lcd.h"
#include "Driver_SPI.h"
#include "main.h"          
#include <string.h>
#include "RTE_Device.h"
#include "Arial12x12.h"
#include <stdio.h> 



static GPIO_InitTypeDef GPIO_InitStruct;
static ARM_SPI_STATUS stat;
static char buffer[512];
static uint32_t positionL1 = 0;
//static const char palabra[] = "Prueba de texto L1";
static uint32_t positionL2 = 0;
//static const char palabra2[] = "Prueba de texto L2";


static uint32_t valor1 = 1234;
static float    valor2 = 3.14159f;

static char linea1[32];
static char linea2[32];
static uint16_t index = 0;

extern ARM_DRIVER_SPI Driver_SPI1;
static ARM_DRIVER_SPI* SPIdrv = &Driver_SPI1;

	void initPines_GPIOs(void){
  //habilitar el reloj para el modulo de comunicacion SPI1 en el microcontrolador
  __HAL_RCC_SPI1_CLK_ENABLE(); 
  
  //CONFIGURACION PIN GPIO-A (RESET)
  __HAL_RCC_GPIOA_CLK_ENABLE(); //habilitamos reloj para GPIO-A
  
  /*Set GPIOF pin RESET*/
  GPIO_InitStruct.Pin = GPIO_PIN_6 ;  
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP; //configuraci?n a nivel alto
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;  

  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET); //da igual si se pone o no
  
  //CONFIGURACION PIN GPIO-F (A0)
    __HAL_RCC_GPIOF_CLK_ENABLE();//habilitamos reloj para GPIO-F

  GPIO_InitStruct.Pin = GPIO_PIN_13 ;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;//configuraci?n a nivel alto
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;  
  
  HAL_GPIO_Init(GPIOF, &GPIO_InitStruct); 
  HAL_GPIO_WritePin(GPIOF, GPIO_PIN_13, GPIO_PIN_SET); //da igual si se pone o no
  
  //CONFIGURACION PIN GPIO-F (CS)
    __HAL_RCC_GPIOD_CLK_ENABLE();//habilitamos reloj para GPIO-D
  GPIO_InitStruct.Pin = GPIO_PIN_14 ;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;//configuraci?n a nivel alto
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;  

  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct); 
  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14, GPIO_PIN_SET); //da igual si se pone o no
//LOS PINES SCK Y MOSI SE INICIALIZAN DESDE EL ARCHIVO RTE_Device.h, NO HAY QUE HACERLO AQU?
}

void LCD_reset(void) {
    SPIdrv->Initialize(NULL); /* Initialize the SPI driver */
    SPIdrv->PowerControl(ARM_POWER_FULL); /* Power up the SPI peripheral */
    /* Configure the SPI to Master, 8-bit mode @20000 kBits/sec */
    SPIdrv->Control(ARM_SPI_MODE_MASTER | ARM_SPI_CPOL1_CPHA1 | ARM_SPI_MSB_LSB | ARM_SPI_DATA_BITS(8),20000000);
   
  /* Se debe generar el pulso de reset para el LCD con la duraci?n adecuada antes de proceder a su configuraci?n. */

	  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14, GPIO_PIN_SET); // CS = 1
		HAL_GPIO_WritePin(GPIOF, GPIO_PIN_13, GPIO_PIN_SET); // A0 = 1

		/* Pulso de RESET: activo en bajo */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET);  // RS = 0
  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14, GPIO_PIN_SET);   // CS = 1
  HAL_GPIO_WritePin(GPIOF, GPIO_PIN_13, GPIO_PIN_RESET); // A0 = 0
  HAL_Delay(1);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET);    // RS = 1
  HAL_Delay(10);
}

void LCD_wr_data(unsigned char data)
{
  // Seleccionar CS = 0;
  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14, GPIO_PIN_RESET);
 // Seleccionar A0 = 1;
  HAL_GPIO_WritePin(GPIOF, GPIO_PIN_13, GPIO_PIN_SET);
 // Escribir un dato (data) usando la funci?n SPIDrv->Send(?);
  SPIdrv->Send(&data, sizeof(data));
 
  do{
    //hace lo siguiente si el estado esta ocupado
    stat = SPIdrv->GetStatus();
  }while(stat.busy); //mientras el estado = 1, es decir, este ocupado
  
 // Seleccionar CS = 1;
  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14, GPIO_PIN_SET);
}

//FUNCION QUE ESCRIBE UN COMANDO EN EL LCD
void LCD_wr_cmd(unsigned char cmd)
{
 // Seleccionar CS = 0;
  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14, GPIO_PIN_RESET);
 // Seleccionar A0 = 0;
  HAL_GPIO_WritePin(GPIOF, GPIO_PIN_13, GPIO_PIN_RESET);

 // Escribir un comando (cmd) usando la funci?n SPIDrv->Send(?);
  SPIdrv->Send(&cmd, sizeof(cmd));
  
 // Esperar a que se libere el bus SPI;
  do{
    //hace lo siguiente si el estado esta ocupado
    stat = SPIdrv->GetStatus();
  }while(stat.busy); //mientras el estado = 1, es decir, este ocupado
  
 // Seleccionar CS = 1;
  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14, GPIO_PIN_SET);
}
// respuesta a la pregunta de clase incluida aqui
void LCD_init() {
    LCD_wr_cmd(0xAE); // Display OFF
    LCD_wr_cmd(0xA2); // relaci?n de tensi?n de polarizaci?n
    LCD_wr_cmd(0xA0); // Direcci?n RAM normal
    LCD_wr_cmd(0xC8); // COM scan normal
    LCD_wr_cmd(0x22); // Relaci?n de resistencias interna = 2
    LCD_wr_cmd(0x2F); // Power ON
    LCD_wr_cmd(0x40); // Start line = 0
    LCD_wr_cmd(0xAF); // Display ON
    LCD_wr_cmd(0x81); // Contraste del display
    LCD_wr_cmd(0x17); // Valor de contraste (aj?stalo a tu gusto)
    LCD_wr_cmd(0xA4); // todos los puntos normales
    LCD_wr_cmd(0xA6); // Display normal (no invertido)
}

void LCD_update(void)
{
 int i;
  
 LCD_wr_cmd(0x00); // 4 bits de la parte baja de la direccion a 0
 LCD_wr_cmd(0x10); // 4 bits de la parte alta de la direccion a 0
 LCD_wr_cmd(0xB0); // Pagina 0
 for(i=0;i<128;i++){
  LCD_wr_data(buffer[i]);
 }

 LCD_wr_cmd(0x00); // 4 bits de la parte baja de la direccion a 0
 LCD_wr_cmd(0x10); // 4 bits de la parte alta de la direccion a 0
 LCD_wr_cmd(0xB1); // Pagina 1
 for(i=128;i<256;i++){
 LCD_wr_data(buffer[i]);
 }

 LCD_wr_cmd(0x00);
 LCD_wr_cmd(0x10);
 LCD_wr_cmd(0xB2); //Pagina 2
 for(i=256;i<384;i++){
 LCD_wr_data(buffer[i]);
 }

 LCD_wr_cmd(0x00);
 LCD_wr_cmd(0x10);
 LCD_wr_cmd(0xB3); // Pagina 3
 for(i=384;i<512;i++){
 LCD_wr_data(buffer[i]);
 }
}

void pintar_cuadrado_8x8(void){
  
  buffer[0]=0xFF; // col entera
  buffer[1]=0x81; // punto arriba del todo y abajo del todo
  buffer[2]=0x81; // punto arriba del todo y abajo del todo
  buffer[3]=0x81; // punto arriba del todo y abajo del todo
  buffer[4]=0x81; // punto arriba del todo y abajo del todo
  buffer[5]=0x81; // punto arriba del todo y abajo del todo
  buffer[6]=0x81; // punto arriba del todo y abajo del todo
  buffer[7]=0xFF; // col entera

}

void pintar_letra_A(){

  buffer[11]=0xFF; // col entera con FE tbn va
  buffer[12]=0x12; // palito y parte de arriba
  buffer[13]=0x12; // palito y parte de arriba
  buffer[14]=0x12; // palito y parte de arriba
  buffer[15]=0x12; // 
  buffer[16]=0x12; // palito y parte de arriba
  buffer[17]=0x12; // palito y parte de arriba
  buffer[18]=0xFF; // col entera con FE tbn va
}

void symbolToLocalBuffer_L1(uint8_t symbol){
    if (symbol < ' ' || symbol > '~') symbol = ' ';   // clamp
    uint16_t offset = 25U * (uint16_t)(symbol - ' ');
    uint8_t width = Arial12x12[offset];               // 1er byte = ancho

    // evita desbordar a la derecha
    if (positionL1 + width > 128) return;             // o haz salto de línea

    for (uint8_t i = 0; i < width; i++) {
        uint8_t value1 = Arial12x12[offset + 1 + i*2];
        uint8_t value2 = Arial12x12[offset + 2 + i*2];
        buffer[positionL1 + i]       = value1;
        buffer[128 + positionL1 + i] = value2;
    }
	positionL1 = positionL1 + Arial12x12[offset];
}

void symbolToLocalBuffer_L2(uint8_t symbol){
    if (symbol < ' ' || symbol > '~') symbol = ' ';   // clamp
    uint16_t offset = 25U * (uint16_t)(symbol - ' ');
    uint8_t width = Arial12x12[offset];               // 1er byte = ancho

    // evita desbordar a la derecha
    if (positionL1 + width > 128) return;             // o haz salto de línea

    for (uint8_t i = 0; i < width; i++) {
        uint8_t value1 = Arial12x12[offset + 1 + i*2];
        uint8_t value2 = Arial12x12[offset + 2 + i*2];
        buffer[positionL2 + i + 256]       = value1;
        buffer[384 + positionL2 + i] = value2;
    }
	positionL2 = positionL2 + Arial12x12[offset];
}

void symbolToLocalBuffer(uint8_t line, uint8_t symbol){
  if(line==1){
    symbolToLocalBuffer_L1(symbol);
  } else if(line==2){
    symbolToLocalBuffer_L2(symbol);
  }
}

void linea_valor1(void){
 sprintf(linea1, "Prueba valor1: %d", valor1);
  for(index=0; index<strlen(linea1); index++){
    symbolToLocalBuffer(1, linea1[index]);
  }
}


void linea_valor2(void){
  sprintf(linea2, "Prueba valor2: %.5f2", (double)valor2);
  for(index=0; index<strlen(linea2); index++){
    symbolToLocalBuffer(2, linea2[index]);
  }

}
  void writeToLCD( char datosline1[32], char datosline2[32]){
	static int i, j;
  positionL1 = 0;
  positionL2 = 0;
	for(i = 0; i < strlen(datosline1); i++){
		symbolToLocalBuffer(1, datosline1[i]);
	}
	for(i = positionL1; i < 128; i++){
		buffer[i] = 0x00;
		buffer[i+128] = 0x00;
	}	
	for(j = 0; j < strlen(datosline2); j++){
		symbolToLocalBuffer(2, datosline2[j]);
	}
	for(j = positionL2; j < 128; j++){
		buffer[j+256] = 0x00;
		buffer[j+384] = 0x00;
	}
  LCD_update();
}