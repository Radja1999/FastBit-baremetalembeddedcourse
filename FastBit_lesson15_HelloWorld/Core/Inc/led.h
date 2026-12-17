#ifndef LED_H_
#define LED_H_

#include "stdint.h"

#define LED_GREEN  12
#define LED_ORANGE 13
#define LED_RED    14
#define LED_BLUE   15

#define DELAY_COUNT_1S  		(1000U)
#define DELAY_COUNT_500MS  		(500U)
#define DELAY_COUNT_250MS 		(250U)
#define DELAY_COUNT_125MS 		(125U)

void delay(uint32_t count);
void led_init(void);
void led_on(void);
void led_off(void);

#endif /* LED_H_ */
