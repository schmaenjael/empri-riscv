#ifndef PANIC_H
#define PANIC_H

#include <stdatomic.h>
#include <stdint.h>

extern _Atomic uint32_t panic_state;

[[noreturn, gnu::format(printf, 1, 2)]] void panic(const char* msg, ...);

#endif // PANIC_H
