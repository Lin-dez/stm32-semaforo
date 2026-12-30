#include "traffic.h"
#include "board.h"

#define YELLOW_MS 2000U
#define CLEAR_MS  1000U
#define PED_MS    5000U

typedef enum { ST_A_GREEN, ST_A_YELLOW, ST_B_GREEN, ST_B_YELLOW, ST_ALL_RED, ST_PED } state_t;

static state_t  s_state;
static state_t  s_next_green;      /* next green after clearance */
static uint32_t s_t0;
static uint32_t s_green_ms = 5000U;
static bool     s_ped_pending;

static void enter(state_t st) {
  s_state = st;
  s_t0 = millis();
  switch (st) {
    case ST_A_GREEN:  lights_set(L_A_GRN | L_B_RED); break;
    case ST_A_YELLOW: lights_set(L_A_YEL | L_B_RED); break;
    case ST_B_GREEN:  lights_set(L_B_GRN | L_A_RED); break;
    case ST_B_YELLOW: lights_set(L_B_YEL | L_A_RED); break;
    case ST_ALL_RED:  lights_set(L_A_RED | L_B_RED); break;
    case ST_PED:      lights_set(L_A_RED | L_B_RED | L_PED); s_ped_pending = false; break;
  }
}

void traffic_init(void) { enter(ST_A_GREEN); }
/* non-blocking: time-based transitions, no HAL_Delay */
void traffic_update(void) {
  if (board_button_take()) { s_ped_pending = true; }
  uint32_t elapsed = millis() - s_t0;

  switch (s_state) {
    case ST_A_GREEN:
      if (elapsed >= s_green_ms) { enter(ST_A_YELLOW); }
      break;
    case ST_A_YELLOW:
      if (elapsed >= YELLOW_MS) { s_next_green = ST_B_GREEN; enter(ST_ALL_RED); }
      break;
    case ST_B_GREEN:
      if (elapsed >= s_green_ms) { enter(ST_B_YELLOW); }
      break;
    case ST_B_YELLOW:
      if (elapsed >= YELLOW_MS) { s_next_green = ST_A_GREEN; enter(ST_ALL_RED); }
      break;
    case ST_ALL_RED:
      if (elapsed >= CLEAR_MS) {
        if (s_ped_pending) { enter(ST_PED); }
        else               { enter(s_next_green); }
      }
      break;
    case ST_PED:
      if (elapsed >= PED_MS) { enter(s_next_green); }
      break;
  }
}

bool traffic_set_green_s(uint32_t s) {
  if (s < 1U || s > 60U) { return false; }
  s_green_ms = s * 1000U;
  return true;
}

uint32_t traffic_green_s(void)     { return s_green_ms / 1000U; }
void     traffic_request_ped(void) { s_ped_pending = true; }
bool     traffic_ped_pending(void) { return s_ped_pending; }

const char *traffic_state_name(void) {
  static const char *const names[] = {"A_VERDE", "A_AMARILLO", "B_VERDE", "B_AMARILLO", "TODO_ROJO", "PEATON"};
  return names[s_state];   /* matches state_t enum order */
}
