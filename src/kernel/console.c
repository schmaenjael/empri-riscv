#include "console.h"

#include "spinlock.h"
#include "uart.h"

#include <stdint.h>

struct console_config
{
  struct spinlock* lock;
  uint32_t         buffer_size;
  uint8_t*         buffer;
  uint32_t         read_index;
  uint32_t         write_index;
  uint32_t         edit_index;
};

#define CONSOLE_BUFFER_SIZE 4096 // keep a power of two

static uint8_t               console_buffer[CONSOLE_BUFFER_SIZE];
static struct spinlock       console_lock   = {0};
static struct console_config console_config = {
    .buffer      = console_buffer,
    .buffer_size = CONSOLE_BUFFER_SIZE,
    .read_index  = 0,
    .write_index = 0,
    .edit_index  = 0,
    .lock        = &console_lock
};

void initialize_console(void)
{
  spinlock_init(console_config.lock, "console");

  // connect read and write system calls
  // to consoleread and consolewrite.
  //  devsw[CONSOLE].read  = consoleread;
  //  devsw[CONSOLE].write = consolewrite;
}
