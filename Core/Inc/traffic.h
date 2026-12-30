#ifndef TRAFFIC_H
#define TRAFFIC_H

#include <stdbool.h>
#include <stdint.h>

void        traffic_init(void);
void        traffic_update(void);
bool        traffic_set_green_s(uint32_t s);   /* 1..60 s, false if invalid */
uint32_t    traffic_green_s(void);
void        traffic_request_ped(void);
bool        traffic_ped_pending(void);
const char *traffic_state_name(void);

#endif
