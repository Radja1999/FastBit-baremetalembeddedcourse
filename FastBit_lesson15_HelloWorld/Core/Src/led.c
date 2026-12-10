
#include <stdint.h>
#include "led.h"

#define RCC_AHB1ENR (*(volatile uint32_t *)0x40023830U)
#define GPIOA_MODER (*(volatile uint32_t *)0x40020000U)
#define GPIOA_BSRR  (*(volatile uint32_t *)0x40020018U)
#define LD2_PIN     5U

void delay(uint32_t count)
{
  for(uint32_t i = 0 ; i < count ; i++);
}

void led_init(void)
{
  RCC_AHB1ENR |= (1U << 0);

  GPIOA_MODER &= ~(3U << (2U * LD2_PIN));
  GPIOA_MODER |= (1U << (2U * LD2_PIN));

  led_off();
}

void led_on(void)
{
  GPIOA_BSRR = (1U << LD2_PIN);
}

void led_off(void)
{
  GPIOA_BSRR = (1U << (LD2_PIN + 16U));
}


