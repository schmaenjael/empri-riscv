#include "platform/qemu_vm.h"

#include "platform.h"
#include "uart.h"

void platform_init(void)
{
  static const struct uart_config uart_config = {
      .fifo_enable = true,
      .baudrate    = 115200,
      .stop_bits   = STOP_BITS_1,
      .parity      = PARITY_NONE,
      .flow_ctrl   = FLOW_CTRL_NONE,
      .data_bits   = DATA_BITS_8
  };

  initialize_uart(UART0_BASE, UART0_CLOCK_HZ, &uart_config);
}
