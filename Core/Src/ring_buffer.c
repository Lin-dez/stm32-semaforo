#include "ring_buffer.h"

bool rb_put(ring_buffer_t *rb, uint8_t b) {
  uint16_t next = (rb->head + 1U) & (RB_SIZE - 1U);   /* power-of-two wrap */
  if (next == rb->tail) { return false; }
  rb->data[rb->head] = b;
  rb->head = next;
  return true;
}

bool rb_get(ring_buffer_t *rb, uint8_t *b) {
  if (rb->head == rb->tail) { return false; }
  *b = rb->data[rb->tail];
  rb->tail = (rb->tail + 1U) & (RB_SIZE - 1U);
  return true;
}
