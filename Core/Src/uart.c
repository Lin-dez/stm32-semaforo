#include "uart.h"
#include "ring_buffer.h"
#include "main.h"
#include <string.h>

extern UART_HandleTypeDef huart2;

static ring_buffer_t s_rx;
static uint8_t s_rx_byte;

void uart_init(void) {
  HAL_UART_Receive_IT(&huart2, &s_rx_byte, 1);   /* arm 1-byte RX interrupt */
}

void uart_putc(char c) {
  HAL_UART_Transmit(&huart2, (uint8_t *)&c, 1, 10);
}

void uart_puts(const char *s) {
  HAL_UART_Transmit(&huart2, (uint8_t *)s, (uint16_t)strlen(s), 100);
}

void uart_put_uint(uint32_t v) {
  char b[11];
  uint8_t i = 0;
  if (v == 0) { uart_putc('0'); return; }
  while (v) { b[i++] = (char)('0' + (v % 10U)); v /= 10U; }
  while (i--) { uart_putc(b[i]); }
}

bool uart_getc(uint8_t *c) { return rb_get(&s_rx, c); }

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
  if (huart->Instance == USART2) {
    rb_put(&s_rx, s_rx_byte);
    HAL_UART_Receive_IT(&huart2, &s_rx_byte, 1);   /* re-arm RX interrupt */
  }
}
/* re-arm RX after UART error */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart) {
  if (huart->Instance == USART2) {
    HAL_UART_Receive_IT(&huart2, &s_rx_byte, 1);
  }
}
