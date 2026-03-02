
#ifndef __LEDS_H
#define __LEDS_H

#include <stdint.h>

extern int32_t  init_LEDS   (void);
extern int32_t  unitialize_LEDS (void);
extern int32_t  on_LEDS           (uint32_t n);
extern int32_t  off_LEDS          (uint32_t n);
extern int32_t  setout_LEDS      (uint32_t n);
extern uint32_t contador_LEDS     (void);

#endif /* __LEDS_H */
