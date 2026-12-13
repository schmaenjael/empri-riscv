#ifndef SPINLOCK_H
#define SPINLOCK_H

#include <stdbool.h>
#include <stdint.h>

struct cpu;
// Mutual exclusion lock.
struct spinlock
{
  uint64_t    locked; // Is the lock held?
  const char* name;   // Name of lock.
  struct cpu* cpu;    // The cpu holding the lock.
};

void     spinlock_init(struct spinlock* lock, const char* name);
void     spinlock_acquire(struct spinlock* lock);
bool     spinlock_try(struct spinlock* lock);
void     spinlock_release(struct spinlock* lock);
uint64_t spinlock_holding(struct spinlock* lock);

#endif // SPINLOCK_H
