#ifndef UART_H
#define UART_H

#include <stdbool.h>
#include <stdint.h>

enum uart_parity_mode
{
  PARITY_NONE,
  PARITY_ODD,
  PARITY_EVEN,
  PARITY_MARK,
  PARITY_SPACE,
};

enum uart_stop_mode
{
  STOP_BITS_0_5,
  STOP_BITS_1,
  STOP_BITS_1_5,
  STOP_BITS_2,
};

enum uart_flow_control_mode
{
  FLOW_CTRL_NONE,
  FLOW_CTRL_RTS_CTS,
  FLOW_CTRL_DTR_DSR,
};

enum uart_data_bits
{
  DATA_BITS_5,
  DATA_BITS_6,
  DATA_BITS_7,
  DATA_BITS_8,
  DATA_BITS_9,
};

struct uart_config
{
  bool                        fifo_enable;
  uint32_t                    baudrate;
  enum uart_parity_mode       parity;
  enum uart_stop_mode         stop_bits;
  enum uart_data_bits         data_bits;
  enum uart_flow_control_mode flow_ctrl;
};

void initialize_uart(uintptr_t base, uint32_t clock_hz, const struct uart_config* uart_config);
void uart_putc(int32_t character);

#endif // UART_H
