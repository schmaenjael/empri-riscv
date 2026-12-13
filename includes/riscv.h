#ifndef RISCV_H
#define RISCV_H

#include <stdint.h>

/* https://github.com/riscv/riscv-isa-manual/releases/download/Priv-v1.12/riscv-privileged-20211203.pdf */
#define MSTATUS_SIE_SHIFT  (1)
#define MSTATUS_MPIE_SHIFT (7)
#define MSTATUS_SPP_SHIFT  (8)
#define MSTATUS_MPP_SHIFT  (11)

#define MSTATUS_MPP_MASK       (3UL << MSTATUS_MPP_SHIFT)
#define MSTATUS_MPP_MACHINE    (3UL << MSTATUS_MPP_SHIFT)
#define MSTATUS_MPP_RESERVED   (2UL << MSTATUS_MPP_SHIFT) // reserved, formerly HYPERVISOR mode
#define MSTATUS_MPP_SUPERVISOR (1UL << MSTATUS_MPP_SHIFT)
#define MSTATUS_MPP_USER       (0UL << MSTATUS_MPP_SHIFT)

/* sstatus is a restricted view of mstatus: same bit positions */
#define SSTATUS_SIE_SHIFT  (1)
#define SSTATUS_SPIE_SHIFT (5)
#define SSTATUS_SPP_SHIFT  (8)

#define SSTATUS_SIE  (1UL << SSTATUS_SIE_SHIFT)  // Supervisor Interrupt Enable
#define SSTATUS_SPIE (1UL << SSTATUS_SPIE_SHIFT) // Supervisor Previous Interrupt Enable

#define SSTATUS_SPP_MASK       (1UL << SSTATUS_SPP_SHIFT) // Supervisor Previous Privilege
#define SSTATUS_SPP_SUPERVISOR (1UL << SSTATUS_SPP_SHIFT)
#define SSTATUS_SPP_USER       (0UL << SSTATUS_SPP_SHIFT)

/* https://docs.riscv.org/reference/isa/_attachments/riscv-privileged.pdf */
#define PMP_A_SHIFT (3)

#define PMPADDR_MAX (0x3fffffffffffffUL)
#define PMP_R       (1UL)
#define PMP_W       (1UL << 1)
#define PMP_X       (1UL << 2)
#define PMP_A_MASK  (3UL << PMP_A_SHIFT)
#define PMP_A_OFF   (0UL << PMP_A_SHIFT)
#define PMP_A_TOR   (1UL << PMP_A_SHIFT)
#define PMP_A_NA4   (2UL << PMP_A_SHIFT)
#define PMP_A_NAPOT (3UL << PMP_A_SHIFT)

#define SATP_MODE_SHIFT (60)
#define SATP_BARE       (0UL << SATP_MODE_SHIFT)
#define SATP_SV39       (8UL << SATP_MODE_SHIFT)
#define SATP_SV48       (9UL << SATP_MODE_SHIFT)
#define SATP_SV57       (10UL << SATP_MODE_SHIFT)

#ifndef __ASSEMBLER__

//* MHARTID - Hart id

/* csrr <value>, mhartid */
__attribute__((always_inline)) static inline uint64_t asm_csrr_mhartid(void)
{
  uint64_t value;
  __asm__ volatile("csrr %0, mhartid" : "=r"(value));
  return value;
}

//* MSTATUS - Machine M-mode status register

/* csrr <value>, mstatus */
__attribute__((always_inline)) static inline uint64_t asm_csrr_mstatus(void)
{
  uint64_t value;
  __asm__ volatile("csrr %0, mstatus" : "=r"(value));
  return value;
}

/* csrw mstatus, <value> */
__attribute__((always_inline)) static inline void asm_csrw_mstatus(uint64_t value)
{
  __asm__ volatile("csrw mstatus, %0" : : "r"(value));
}

//* SSTATUS - Supervisor S-mode status register

/* csrr <value>, sstatus */
__attribute__((always_inline)) static inline uint64_t asm_csrr_sstatus(void)
{
  uint64_t value;
  __asm__ volatile("csrr %0, sstatus" : "=r"(value));
  return value;
}

/* csrw sstatus, <value> */
__attribute__((always_inline)) static inline void asm_csrw_sstatus(uint64_t value)
{
  __asm__ volatile("csrw sstatus, %0" : : "r"(value) : "memory");
}

/* csrs sstatus, <mask> - set the bits of <mask> */
__attribute__((always_inline)) static inline void asm_csrs_sstatus(uint64_t mask)
{
  __asm__ volatile("csrs sstatus, %0" : : "rK"(mask) : "memory");
}

/* csrc sstatus, <mask> - clear the bits of <mask> */
__attribute__((always_inline)) static inline void asm_csrc_sstatus(uint64_t mask)
{
  __asm__ volatile("csrc sstatus, %0" : : "rK"(mask) : "memory");
}

/* csrrc <old>, sstatus, <mask> - clear the bits of <mask>, return the old value */
__attribute__((always_inline)) static inline uint64_t asm_csrrc_sstatus(uint64_t mask)
{
  uint64_t old;
  __asm__ volatile("csrrc %0, sstatus, %1" : "=r"(old) : "rK"(mask) : "memory");
  return old;
}

//* MIE - Machine Interrupt Enabled

/* csrr <value>, mie */
__attribute__((always_inline)) static inline uint64_t asm_csrr_mie(void)
{
  uint64_t value;
  __asm__ volatile("csrr %0, mie" : "=r"(value));
  return value;
}

/* csrw mie, <value> */
__attribute__((always_inline)) static inline void asm_csrw_mie(uint64_t value)
{
  __asm__ volatile("csrw mie, %0" : : "r"(value));
}

//* MEPC - Machine Exception Program Counter
// the target to which the next "mret" jumps to, *often* after traps

/* csrr <value>, mepc */
__attribute__((always_inline)) static inline uintptr_t asm_csrr_mepc(void)
{
  uintptr_t value;
  __asm__ volatile("csrr %0, mepc" : "=r"(value));
  return value;
}

/* csrw mepc, <value> */
__attribute__((always_inline)) static inline void asm_csrw_mepc(uintptr_t value)
{
  __asm__ volatile("csrw mepc, %0" : : "r"(value));
}

//* Flush TLB

/* sfence.vma zero, zero */
__attribute__((always_inline)) static inline void asm_flush_tlb(void)
{
  __asm__ volatile("sfence.vma zero, zero" ::: "memory");
}

//* TP - Thread pointer
// the only general-purpose register GCC never allocates (psABI), so C code may write it

/* mv <value>, tp */
__attribute__((always_inline)) static inline uint64_t asm_read_hartid(void)
{
  uint64_t value;
  __asm__ volatile("mv %0, tp" : "=r"(value));
  return value;
}

/* mv tp, <value> */
__attribute__((always_inline)) static inline void asm_write_hartid(uint64_t value)
{
  __asm__ volatile("mv tp, %0" : : "r"(value));
}

//* PMP - Physical Memory Protection
// Physical Memory Protection

/* csrw pmpcfg0, <value> */
__attribute__((always_inline)) static inline void asm_csrw_pmpcfg0(uint64_t value)
{
  __asm__ volatile("csrw pmpcfg0, %0" : : "r"(value));
}

/* csrw pmpaddr0, <value> */
__attribute__((always_inline)) static inline void asm_csrw_pmpaddr0(uint64_t value)
{
  __asm__ volatile("csrw pmpaddr0, %0" : : "r"(value));
}

//* SATP - Supervisor Address Translation and Protection

/* csrw satp, <value> */
__attribute__((always_inline)) static inline void asm_csrw_satp(uint64_t value)
{
  __asm__ volatile("csrw satp, %0" : : "r"(value));
}

/* csrr <value>, satp */
__attribute__((always_inline)) static inline uint64_t asm_csrr_satp(void)
{
  uint64_t value;
  __asm__ volatile("csrr %0, satp" : "=r"(value));
  return value;
}

//* General

/* mret */
__attribute__((always_inline)) static inline void asm_mret(void)
{
  __asm__ volatile("mret");
}

#endif // __ASSEMBLER__
#endif // RISCV_H
