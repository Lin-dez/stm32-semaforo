#include "cli.h"
#include "uart.h"
#include "traffic.h"
#include "board.h"
#include <string.h>

#define CLI_LINE_MAX 32U

static char    s_line[CLI_LINE_MAX];
static uint8_t s_len;

static void cmd_status(void) {
  uart_puts("estado: ");          uart_puts(traffic_state_name());
  uart_puts("\r\nverde (s): ");   uart_put_uint(traffic_green_s());
  uart_puts("\r\npeaton pendiente: "); uart_puts(traffic_ped_pending() ? "si" : "no");
  uart_puts("\r\nuptime (ms): ");  uart_put_uint(millis());
  uart_puts("\r\n");
}

/* ok = false if invalid */
static uint32_t parse_uint(const char *s, bool *ok) {
  uint32_t v = 0;
  *ok = false;
  while (*s >= '0' && *s <= '9') {
    v = v * 10U + (uint32_t)(*s - '0');
    if (v > 100000U) { return 0; }
    *ok = true;
    s++;
  }
  if (*s != '\0') { *ok = false; }
  return v;
}

static void execute(const char *cmd) {
  if (strcmp(cmd, "help") == 0) {
    uart_puts("comandos: help | status | ped | set_time <1-60>\r\n");
  } else if (strcmp(cmd, "status") == 0) {
    cmd_status();
  } else if (strcmp(cmd, "ped") == 0) {
    traffic_request_ped();
    uart_puts("ok\r\n");
  } else if (strncmp(cmd, "set_time ", 9) == 0) {
    bool ok;
    uint32_t v = parse_uint(cmd + 9, &ok);
    if (ok && traffic_set_green_s(v)) { uart_puts("ok\r\n"); }
    else { uart_puts("error: usa set_time 1..60\r\n"); }
  } else {
    uart_puts("comando desconocido, escribe help\r\n");
  }
}
/* drain UART ISR ring buffer without blocking */
void cli_poll(void) {
  uint8_t c;
  while (uart_getc(&c)) {
    if (c == '\r' || c == '\n') {
      if (s_len == 0) { continue; }
      uart_puts("\r\n");
      s_line[s_len] = '\0';
      execute(s_line);
      s_len = 0;
      uart_puts("> ");
    } else if (c == 0x7F || c == '\b') {
      if (s_len > 0) { s_len--; uart_puts("\b \b"); }
    } else if (s_len < CLI_LINE_MAX - 1U) {
      s_line[s_len++] = (char)c;
      uart_putc((char)c);
    }
  }
}
