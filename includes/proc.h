#ifndef PROC_H
#define PROC_H

#include "config.h"
#include "spinlock.h"

#include <stdint.h>

struct context
{
  uint64_t ra;
  uint64_t sp;

  // callee-saved
  uint64_t s0;
  uint64_t s1;
  uint64_t s2;
  uint64_t s3;
  uint64_t s4;
  uint64_t s5;
  uint64_t s6;
  uint64_t s7;
  uint64_t s8;
  uint64_t s9;
  uint64_t s10;
  uint64_t s11;
};

enum procstate
{
  UNUSED,
  USED,
  SLEEPING,
  RUNNABLE,
  RUNNING,
  ZOMBIE
};

struct proc
{
  struct spinlock lock;
  enum procstate  state;
};

struct cpu
{
  uint64_t       id;                 // CPU hartid
  struct proc*   process;            // The process running on this cpu, or null.
  struct context context;            // swtch() here to enter scheduler().
  int64_t        push_off_depth;     // Depth of push_off() nesting.
  int64_t        interrupts_enabled; // Were interrupts enabled before push_off()?
};

extern struct cpu cpus[MAX_NCPU];

#endif // PROC_H
