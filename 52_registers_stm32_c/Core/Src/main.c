#define PERIPH_BASE (0x40000000UL)
#define AHB1_PERIPH_OFFSET (0x00020000)
#define AHB1_PERIPH_BASE (PERIPH_BASE + AHB1_PERIPH_OFFSET)

#define GPIOA_OFFSET (0x0)
#define GPIOA_BASE (AHB1_PERIPH_BASE + GPIOA_OFFSET)
#define GPIOC_OFFSET (0x0800)
#define GPIOC_BASE (AHB1_PERIPH_BASE + GPIOC_OFFSET)

#define RCC_OFFSET (0x3800)
#define RCC_BASE (AHB1_PERIPH_BASE + RCC_OFFSET)

#define AHB1ENR_OFFSET (0x30)
#define RCC_AHB1ENR (*(volatile unsigned int *)(RCC_BASE + AHB1ENR_OFFSET))
#define GPIOAEN (0x1 << 0)
#define GPIOCEN (0x1 << 2)

#define MODER_OFFSET (0x0)
#define PUPDR_OFFSET (0x0C)
#define GPIOA_MODER (*(volatile unsigned int *)(GPIOA_BASE + MODER_OFFSET))
#define GPIOC_MODER (*(volatile unsigned int *)(GPIOC_BASE + MODER_OFFSET))
#define GPIOC_PUPDR (*(volatile unsigned int *)(GPIOC_BASE + PUPDR_OFFSET))

#define ODR_OFFSET (0x14)
#define GPIOA_ODR (*(volatile unsigned int *)(GPIOA_BASE + ODR_OFFSET))

#define IDR_OFFSET (0x10)
#define GPIOC_IDR (*(volatile unsigned int *)(GPIOC_BASE + IDR_OFFSET))

#define PIN5 (0x1 << 5)
#define LED_PIN PIN5
#define PIN13 (0x1 << 13)
#define BUTTON PIN13

#define DELAY_SHORT 100000
#define DELAY_LONG 500000

void delay_custom(unsigned int delay)
{
  for (int i = 0; i < delay; i++)
  {
    // do nothing
    asm("nop");
  }
}

int main(void)
{
  RCC_AHB1ENR |= (GPIOAEN | GPIOCEN);

  GPIOA_MODER |= (1 << 10);
  GPIOA_MODER &= ~(1 << 11);

  GPIOC_MODER &= ~(11 << 26);
  GPIOC_PUPDR |= (1 << 26);
  GPIOC_PUPDR &= ~(1 << 27);
  while (1)
  {
    GPIOA_ODR ^= PIN5;

    if (GPIOC_IDR & BUTTON)
    {
      delay_custom(DELAY_SHORT);
    }
    else
    {
      delay_custom(DELAY_LONG);
    }
  }
  return 0;
}
