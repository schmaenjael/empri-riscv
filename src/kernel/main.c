#include "config.h"
#include "console.h"
#include "platform.h"
#include "riscv.h"

volatile static int started = 0;

static inline void bootstrap_system(void)
{
  platform_init();
  initialize_console();
}

static void bootstrap_hart(void)
{
}

void main(void)
{
  if (asm_read_hartid() == master_hartid)
  {
    bootstrap_system();

    __atomic_store_n(&started, 1, __ATOMIC_RELEASE);
  }
  else
  {
    while (__atomic_load_n(&started, __ATOMIC_ACQUIRE) == 0)
      ;
  }

  bootstrap_hart();

  // TODO: setup scheduler
  for (;;)
    ;
}
