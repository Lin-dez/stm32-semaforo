#include "board.h"
#include "main.h"

typedef struct {
  GPIO_TypeDef *port;
  uint16_t pin;
} pin_t;

static const pin_t k_lights[7] = {
  {GPIOA, GPIO_PIN_0}, {GPIOA, GPIO_PIN_1}, {GPIOA, GPIO_PIN_4},   /* street A: red, yellow, green */
  {GPIOB, GPIO_PIN_0}, {GPIOC, GPIO_PIN_1}, {GPIOC, GPIO_PIN_0},   /* street B: red, yellow, green */
  {GPIOA, GPIO_PIN_5}                                              /* pedestrian (LD2) */
};

static volatile uint8_t  s_button_flag;
static volatile uint32_t s_last_press;

uint32_t millis(void) { return HAL_GetTick(); }

void lights_set(uint8_t mask) {
  for (uint8_t i = 0; i < 7; i++) {
    HAL_GPIO_WritePin(k_lights[i].port, k_lights[i].pin,
                      (mask & (1U << i)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
  }
}

/* HAL EXTI callback for user button */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
  if (GPIO_Pin == GPIO_PIN_13) {
    uint32_t now = HAL_GetTick();
    if ((now - s_last_press) >= 200U) {      /* 200 ms debounce */
      s_last_press = now;
      s_button_flag = 1;
    }
  }
}

bool board_button_take(void) {
  __disable_irq();
  bool pressed = (s_button_flag != 0);
  s_button_flag = 0;
  __enable_irq();
  return pressed;
}

void board_init(void) {
  lights_set(0);
}
