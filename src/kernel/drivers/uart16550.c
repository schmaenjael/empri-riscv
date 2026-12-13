#include "spinlock.h"
#include "uart.h"

#define Reg(register) ((volatile uint8_t*) (uart_base + (register)))

#define ReadReg(register)         (*(Reg(register)))
#define WriteReg(register, value) (*(Reg(register)) = (value))

#define IER_DISABLE_ALL 0x00

/* http://byterunner.com/16550.html */
#define RHR 0 // receive holding register (for input bytes)
#define THR 0 // transmit holding register (for output bytes)
#define IER 1 // interrupt enable register
#define FCR 2 // FIFO control register
#define ISR 2 // interrupt status register
#define LCR 3 // line control register
#define LSR 5 // line status register
#define DLL 0 // LCR baud rate
#define DLM 1 // LCR baud rate

#define IER_RX_ENABLE    (1 << 0) // receiver interrupts
#define IER_TX_ENABLE    (1 << 1) // transmit interrupts
#define FCR_FIFO_ENABLE  (1 << 0)
#define FCR_FIFO_DISABLE (0 << 0)
#define FCR_FIFO_CLEAR   (3 << 1) // clear the content of the two FIFOs
#define LCR_BAUD_LATCH   (1 << 7) // special mode to set baud rate
#define LSR_RX_READY     (1 << 0) // input is waiting to be read from RHR
#define LSR_TX_EMPTY     (1 << 5) // THR can accept another character to send

#define LCR_WORD_LENGTH_5     (0)
#define LCR_WORD_LENGTH_6     (1)
#define LCR_WORD_LENGTH_7     (2)
#define LCR_WORD_LENGTH_8     (3)
#define LCR_PARITY_OFF        (0)
#define LCR_STOP_BIT_MODE_1   (0)
#define LCR_STOP_BIT_MODE_1_5 (1 << 2)
#define LCR_STOP_BIT_MODE_2   (1 << 2)
#define LCR_PARITY_ENABLE     (1 << 3)
#define LCR_PARITY_EVEN       (1 << 4)
#define LCR_PARITY_STICK      (1 << 5)

#define FIELD_INVALID (0xff)

static uintptr_t       uart_base;
static struct spinlock tx_lock;
// TODO: static bool            tx_busy;
// TODO: static bool            tx_wait_channel;

static uint8_t lcr_word_length_bits(enum uart_data_bits data_bits)
{
  switch (data_bits)
  {
    case DATA_BITS_5:
      return LCR_WORD_LENGTH_5;
    case DATA_BITS_6:
      return LCR_WORD_LENGTH_6;
    case DATA_BITS_7:
      return LCR_WORD_LENGTH_7;
    case DATA_BITS_8:
      return LCR_WORD_LENGTH_8;
    case DATA_BITS_9: // the 16550 has no 9-bit mode
      return FIELD_INVALID;
  }
  return FIELD_INVALID;
}

// The 16550 has no automatic flow control.
static bool flow_control_supported(enum uart_flow_control_mode mode)
{
  switch (mode)
  {
    case FLOW_CTRL_NONE:
      return true;
    case FLOW_CTRL_RTS_CTS:
    case FLOW_CTRL_DTR_DSR:
      return false;
  }
  return false;
}

static uint8_t lcr_parity_bits(enum uart_parity_mode mode)
{
  switch (mode)
  {
    case PARITY_NONE:
      return LCR_PARITY_OFF;
    case PARITY_ODD:
      return LCR_PARITY_ENABLE;
    case PARITY_EVEN:
      return LCR_PARITY_ENABLE | LCR_PARITY_EVEN;
    case PARITY_MARK:
      return LCR_PARITY_ENABLE | LCR_PARITY_STICK;
    case PARITY_SPACE:
      return LCR_PARITY_ENABLE | LCR_PARITY_EVEN | LCR_PARITY_STICK;
  }
  return FIELD_INVALID;
}

static uint8_t lcr_stop_bits(enum uart_stop_mode mode, enum uart_data_bits data_bits)
{
  bool five_bits = (data_bits == DATA_BITS_5);

  switch (mode)
  {
    case STOP_BITS_0_5:
      return FIELD_INVALID;
    case STOP_BITS_1:
      return LCR_STOP_BIT_MODE_1;
    case STOP_BITS_1_5:
      return five_bits ? LCR_STOP_BIT_MODE_1_5 : FIELD_INVALID;
    case STOP_BITS_2:
      return five_bits ? FIELD_INVALID : LCR_STOP_BIT_MODE_2;
  }
  return FIELD_INVALID;
}

void initialize_uart(uintptr_t base, uint32_t clock_hz, const struct uart_config* uart_config)
{
  if (uart_config->baudrate == 0 || uart_config->baudrate >= 230400)
  {
    return;
  }

  // TODO: replace UART0_CLOCK_HZ with clock-frequency in UART node
  uart_base                   = base;
  uint32_t divisor            = clock_hz / (16 * uart_config->baudrate);
  uint8_t  divisor_lower_bit  = divisor & 0xFF;
  uint8_t  divisor_higher_bit = (divisor >> 8) & 0xFF;

  uint8_t parity_bits = lcr_parity_bits(uart_config->parity);
  uint8_t data_bits   = lcr_word_length_bits(uart_config->data_bits);
  uint8_t stop_bits   = lcr_stop_bits(uart_config->stop_bits, uart_config->data_bits);

  if (data_bits == FIELD_INVALID || parity_bits == FIELD_INVALID || stop_bits == FIELD_INVALID ||
      !flow_control_supported(uart_config->flow_ctrl))
  {
    return;
  }

  /* disable all interrupts */
  WriteReg(IER, IER_DISABLE_ALL);

  // special mode to set baud rate.
  WriteReg(LCR, LCR_BAUD_LATCH);
  WriteReg(DLL, divisor_lower_bit);
  WriteReg(DLM, divisor_higher_bit);

  WriteReg(LCR, parity_bits | data_bits | stop_bits);

  // reset and enable/disable FIFOs.
  WriteReg(FCR, (uart_config->fifo_enable ? FCR_FIFO_ENABLE : FCR_FIFO_DISABLE) | FCR_FIFO_CLEAR);

  // enable transmit and receive interrupts.
  WriteReg(IER, IER_TX_ENABLE | IER_RX_ENABLE);

  spinlock_init(&tx_lock, "uart_lock");
}

void uart_putc(int32_t character)
{
}
