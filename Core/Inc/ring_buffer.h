#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdbool.h>
#include <stdint.h>

#define RB_SIZE 64U   /* must be power of two */

typedef struct {
  uint8_t data[RB_SIZE];
  volatile uint16_t head;
  volatile uint16_t tail;
} ring_buffer_t;

bool rb_put(ring_buffer_t *rb, uint8_t b);
bool rb_get(ring_buffer_t *rb, uint8_t *b);

#endif
