#include "config.h"
#include "riscv.h"

#include <stdint.h>

void main(void);

__attribute__((aligned(16))) uint8_t stack0[STACK_SIZE * MAX_NCPU];

// entry.S -j-> in M-mode
/*
 * => switch from M-mode to S-mode
 * => disable paging
 * => grant supervisor memory access via PMP
 * => store hartid to register <tp>
 * => jump to main function in S-mode at the end
 */
void start(void) // uint64_t hartid, uintptr_t dtb could be parameters
{
  // switch from M-mode to S-mode after next "mret"
  uint64_t mstatus = asm_csrr_mstatus();
  mstatus &= ~MSTATUS_MPP_MASK;
  mstatus |= MSTATUS_MPP_SUPERVISOR;
  asm_csrw_mstatus(mstatus);

  // disable paging
  asm_csrw_satp(SATP_BARE);

  // jump to main after mret
  asm_csrw_mepc((uintptr_t) main);

  // Grant Supervisor-Mode access to all Physical Memory
  asm_csrw_pmpaddr0(PMPADDR_MAX);
  asm_csrw_pmpcfg0(PMP_R | PMP_W | PMP_X | PMP_A_TOR);

  // store mhartid in tp
  uint64_t mhartid = asm_csrr_mhartid();
  asm_write_hartid(mhartid);

  asm_mret();
}
