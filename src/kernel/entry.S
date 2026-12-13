#include "config.h"

.section .data
.balign 4
bss_ready:
    .word 0
master_ticket:
    .word 0

.global master_hartid
.balign 8
master_hartid:
    .dword 0 // sets the hartid of the master core

.section .text.entry

.global _entry
// for this _entry, t5, t6 are fixed and may not be overriden
_entry:
    csrr t5, mhartid
    li t1, MAX_NCPU
    bgeu t5, t1, spin

    call .Linitialize_stack
    
    // setup lottery for remainder
    // every hart swaps in 1; only the first hart reads back 0
    la t0, master_ticket
    la t6, bss_ready
    li t2, 1
    amoswap.w t2, t2, (t0)
    bnez t2, .Lwait_bss_ready

    // only the winner writes its hart id
    la t0, master_hartid
    sd t5, 0(t0)

    // master clears .bss
    call .Lclear_bss
    fence   w, w
    li t4, 1
    sw t4, 0(t6)

    // everyone checks if its complete (also master)
.Lwait_bss_ready:
    lw t3, 0(t6)
    beqz t3, .Lwait_bss_ready
    fence   r, rw

    // initialize start() on each hart
    call start
spin: 
    j spin

// initialize stack of size STACK_SIZE
.Linitialize_stack:
    la sp, stack0
    li t0, STACK_SIZE
    mv t1, t5
    addi t1, t1, 1
    mul t0, t0, t1
    add sp, sp, t0
    ret

.Lclear_bss:
    la t0, _bss_start
    la t1, _bss_end

    .Lclear_bss_loop:
    bgeu t0, t1, .Lclear_bss_done 
    sd zero, 0(t0)
    addi t0, t0, 8
    j .Lclear_bss_loop
    .Lclear_bss_done:
    ret
