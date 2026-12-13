#include "panic.h"

#include <stdarg.h>
#include <stdatomic.h>
#include <stdint.h>

_Atomic uint32_t panic_state = 0;

//! PANIC! in the Disco - irrecoverable failure
[[noreturn, gnu::format(printf, 1, 2)]] void panic(const char* msg, ...)
{
  (void) atomic_exchange(&panic_state, 1);

  va_list ap;
  va_start(ap, msg);
  (void) msg;
  va_end(ap);

  for (;;)
    ;
}
