
#include "stm32f4xx_hal.h"
#include "leds.h"

/* GPIO Pin identifier */
typedef struct {
  GPIO_TypeDef *port;
  uint16_t      pin;
  uint16_t      state;
} LEDPIN;

/* LED GPIO Pins */
static const LEDPIN leds[] = {
  { GPIOB, GPIO_PIN_0, 0U },
  { GPIOB, GPIO_PIN_7, 0U },
  { GPIOB, GPIO_PIN_14, 0U },
  { GPIOD, GPIO_PIN_11, 0U },
  { GPIOD, GPIO_PIN_12, 0U },
  { GPIOD, GPIO_PIN_13, 0U }
};

#define PARPADEOS (sizeof(leds)/sizeof(LEDPIN))

int32_t init_LEDS (void) {
  GPIO_InitTypeDef GPIO_InitStruct;
  
   /* LEDS */
  __GPIOB_CLK_ENABLE();
  GPIO_InitStruct.Pin   = GPIO_PIN_0 | GPIO_PIN_7 | GPIO_PIN_14;
  GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull  = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
 
  /* RGB */
  
  __GPIOD_CLK_ENABLE();
  GPIO_InitStruct.Pin   = GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_13;
  GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull  = GPIO_PULLDOWN;
  GPIO_InitStruct.Speed = GPIO_SPEED_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  return 0;
}

int32_t unitialize_LEDS (void) {

  HAL_GPIO_DeInit(GPIOB, GPIO_PIN_0 | GPIO_PIN_7 | GPIO_PIN_14 );
  HAL_GPIO_DeInit(GPIOD, GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_13 );
  return 0;
}

int32_t on_LEDS (uint32_t num) {
  int32_t  resultado= 0;
  uint8_t n;
   if (n < 3) {
    HAL_GPIO_WritePin(leds[n].port, leds[n].pin, GPIO_PIN_SET);
  } else if (n >= 3 & n <= 6){
    HAL_GPIO_WritePin(leds[n].port, leds[n].pin, GPIO_PIN_RESET);
  }
  else {
    resultado = -1;
  }

  return resultado;
}


int32_t off_LEDS (uint32_t num) {
  int32_t resultado = 0;
  uint8_t n;
   if (n < 3) {
    HAL_GPIO_WritePin(leds[n].port, leds[n].pin, GPIO_PIN_RESET);
  } else if (n >= 3 & n <= 6){
    HAL_GPIO_WritePin(leds[n].port, leds[n].pin, GPIO_PIN_SET);
  }
  else {
    resultado = -1;
  }

  return resultado;
}

int32_t setout_LEDS (uint32_t n) {
  uint32_t num;
  for (num = 0; num < PARPADEOS; num++) {
    if (num & (1 << num)) on_LEDS (num);
    else                off_LEDS(num);
  }
  return 0;
}

uint32_t contador_LEDS (void) {
  return PARPADEOS;
}
