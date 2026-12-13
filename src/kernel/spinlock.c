#include "spinlock.h"

#include "proc.h"
#include "riscv.h"

#include <stdbool.h>
#include <stdint.h>

void spinlock_init(struct spinlock* lock, const char* name)
{
  lock->name   = name;
  lock->locked = false;
  lock->cpu    = 0;
}

void spinlock_acquire(struct spinlock* lock)
{
  // push_off();
  if (spinlock_holding(lock))
  {
    //! panic code
    for (;;)
      ;
  }

  lock->locked = true;
}

bool spinlock_try(struct spinlock* lock)
{
  // push_off();
  return false;
}

void spinlock_release(struct spinlock* lock)
{
}

uint64_t spinlock_holding(struct spinlock* lock)
{
  uint64_t r;
  r = (lock->locked && lock->cpu->id == asm_read_hartid());
  return r;
}
