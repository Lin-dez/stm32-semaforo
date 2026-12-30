#ifndef BOARD_H
#define BOARD_H

#include <stdbool.h>
#include <stdint.h>

/* Light bitmask: one bit per LED */
#define L_A_RED (1U << 0)
#define L_A_YEL (1U << 1)
#define L_A_GRN (1U << 2)
#define L_B_RED (1U << 3)
#define L_B_YEL (1U << 4)
#define L_B_GRN (1U << 5)
#define L_PED   (1U << 6)

void     board_init(void);
void     lights_set(uint8_t mask);
uint32_t millis(void);
bool     board_button_take(void);     /* true if pressed (clears flag) */

#endif
