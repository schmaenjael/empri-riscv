/*
 * File:          config.h
 * Author(s):     manempri
 *
 * Description:   fixed configuration parameters for the kernel
 */

#ifndef CONFIG_H
#define CONFIG_H

#define MAX_NCPU   16   // maximum number of CPUs
#define STACK_SIZE 4096 // size of the stack in bytes
#define PAGE_SIZE  4096 // size of pages in bytes

/* protect C-only code from hurting poor assembly */
#ifndef __ASSEMBLER__
#include <stdint.h>

extern uint8_t  stack0[];
extern uint64_t master_hartid;

#endif // __ASSEMBLER__
#endif // CONFIG_H
