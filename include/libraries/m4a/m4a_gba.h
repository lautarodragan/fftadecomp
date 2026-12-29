/* GBA definitions used by the m4a (MusicPlayer2000) sound driver sources:
 * a subset of SAT-R/sa2 393357f include/gba/ (types.h, defines.h, io_reg.h,
 * syscall.h, cpuset_macros.h, dma_macros.h) for the GBA platform, kept as
 * written there (authorship retained; no license grant inferred). */
#ifndef FFTA_LIBRARIES_M4A_GBA_H
#define FFTA_LIBRARIES_M4A_GBA_H

#include "ffta/types.h"

typedef volatile u8 vu8;
typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef u8 bool8;
typedef s32 intptr_t;
typedef u32 uintptr_t;
typedef u32 size_t;

#define NULL ((void *)0)

typedef volatile u8 reg_u8;
typedef volatile u16 reg_u16;
typedef volatile u32 reg_u32;

#define CPU_SET_16BIT 0x00000000
#define CPU_SET_32BIT 0x04000000

#define EWRAM_DATA __attribute__((section("ewram_data")))
#define UNUSED __attribute__((unused))
#define ALIGNED(n) __attribute__((aligned(n)))
#define SOUND_INFO_PTR (*(struct SoundMixerState **)0x3007FF0)
#define REG_BASE 0x4000000 // I/O register base address
#define REG_OFFSET_VCOUNT      0x6
#define REG_OFFSET_SOUND       0x60
#define REG_OFFSET_NR10        REG_OFFSET_SOUND + 0x0
#define REG_OFFSET_NR11        REG_OFFSET_SOUND + 0x2
#define REG_OFFSET_NR12        REG_OFFSET_SOUND + 0x3
#define REG_OFFSET_NR13        REG_OFFSET_SOUND + 0x4
#define REG_OFFSET_NR14        REG_OFFSET_SOUND + 0x5
#define REG_OFFSET_NR21        REG_OFFSET_SOUND + 0x8
#define REG_OFFSET_NR22        REG_OFFSET_SOUND + 0x9
#define REG_OFFSET_NR23        REG_OFFSET_SOUND + 0xC
#define REG_OFFSET_NR24        REG_OFFSET_SOUND + 0xD
#define REG_OFFSET_NR30        REG_OFFSET_SOUND + 0x10
#define REG_OFFSET_NR31        REG_OFFSET_SOUND + 0x12
#define REG_OFFSET_NR32        REG_OFFSET_SOUND + 0x13
#define REG_OFFSET_NR33        REG_OFFSET_SOUND + 0x14
#define REG_OFFSET_NR34        REG_OFFSET_SOUND + 0x15
#define REG_OFFSET_NR41        REG_OFFSET_SOUND + 0x18
#define REG_OFFSET_NR42        REG_OFFSET_SOUND + 0x19
#define REG_OFFSET_NR43        REG_OFFSET_SOUND + 0x1c
#define REG_OFFSET_NR44        REG_OFFSET_SOUND + 0x1d
#define REG_OFFSET_SOUNDCNT_L  REG_OFFSET_SOUND + 0x20
#define REG_OFFSET_NR50        REG_OFFSET_SOUND + 0x20
#define REG_OFFSET_NR51        REG_OFFSET_SOUND + 0x21
#define REG_OFFSET_SOUNDCNT_H  REG_OFFSET_SOUND + 0x22
#define REG_OFFSET_SOUNDCNT_X  REG_OFFSET_SOUND + 0x24
#define REG_OFFSET_SOUNDBIAS_H REG_OFFSET_SOUND + 0x29
#define REG_OFFSET_WAVE_RAM0   REG_OFFSET_SOUND + 0x30
#define REG_OFFSET_WAVE_RAM1   REG_OFFSET_SOUND + 0x34
#define REG_OFFSET_WAVE_RAM2   REG_OFFSET_SOUND + 0x38
#define REG_OFFSET_WAVE_RAM3   REG_OFFSET_SOUND + 0x3c
#define REG_OFFSET_FIFO_A      REG_OFFSET_SOUND + 0x40
#define REG_OFFSET_DMA1SAD     0xbc
#define REG_OFFSET_DMA1DAD     0xc0
#define REG_OFFSET_DMA1CNT     0xc4
#define REG_OFFSET_DMA1CNT_H   0xc6
#define REG_OFFSET_TM0CNT_L    0x100
#define REG_OFFSET_TM0CNT_H    0x102
#define REG_ADDR_VCOUNT      (REG_BASE + REG_OFFSET_VCOUNT)
#define REG_ADDR_NR10        (REG_BASE + REG_OFFSET_NR10)
#define REG_ADDR_NR11        (REG_BASE + REG_OFFSET_NR11)
#define REG_ADDR_NR12        (REG_BASE + REG_OFFSET_NR12)
#define REG_ADDR_NR13        (REG_BASE + REG_OFFSET_NR13)
#define REG_ADDR_NR14        (REG_BASE + REG_OFFSET_NR14)
#define REG_ADDR_NR21        (REG_BASE + REG_OFFSET_NR21)
#define REG_ADDR_NR22        (REG_BASE + REG_OFFSET_NR22)
#define REG_ADDR_NR23        (REG_BASE + REG_OFFSET_NR23)
#define REG_ADDR_NR24        (REG_BASE + REG_OFFSET_NR24)
#define REG_ADDR_NR30        (REG_BASE + REG_OFFSET_NR30)
#define REG_ADDR_NR31        (REG_BASE + REG_OFFSET_NR31)
#define REG_ADDR_NR32        (REG_BASE + REG_OFFSET_NR32)
#define REG_ADDR_NR33        (REG_BASE + REG_OFFSET_NR33)
#define REG_ADDR_NR34        (REG_BASE + REG_OFFSET_NR34)
#define REG_ADDR_NR41        (REG_BASE + REG_OFFSET_NR41)
#define REG_ADDR_NR42        (REG_BASE + REG_OFFSET_NR42)
#define REG_ADDR_NR43        (REG_BASE + REG_OFFSET_NR43)
#define REG_ADDR_NR44        (REG_BASE + REG_OFFSET_NR44)
#define REG_ADDR_SOUNDCNT_L  (REG_BASE + REG_OFFSET_SOUNDCNT_L)
#define REG_ADDR_NR50        (REG_BASE + REG_OFFSET_NR50)
#define REG_ADDR_NR51        (REG_BASE + REG_OFFSET_NR51)
#define REG_ADDR_SOUNDCNT_H  (REG_BASE + REG_OFFSET_SOUNDCNT_H)
#define REG_ADDR_SOUNDCNT_X  (REG_BASE + REG_OFFSET_SOUNDCNT_X)
#define REG_ADDR_SOUNDBIAS_H (REG_BASE + REG_OFFSET_SOUNDBIAS_H)
#define REG_ADDR_WAVE_RAM0   (REG_BASE + REG_OFFSET_WAVE_RAM0)
#define REG_ADDR_WAVE_RAM1   (REG_BASE + REG_OFFSET_WAVE_RAM1)
#define REG_ADDR_WAVE_RAM2   (REG_BASE + REG_OFFSET_WAVE_RAM2)
#define REG_ADDR_WAVE_RAM3   (REG_BASE + REG_OFFSET_WAVE_RAM3)
#define REG_ADDR_FIFO_A      (REG_BASE + REG_OFFSET_FIFO_A)
#define REG_ADDR_DMA1SAD     (REG_BASE + REG_OFFSET_DMA1SAD)
#define REG_ADDR_DMA1DAD     (REG_BASE + REG_OFFSET_DMA1DAD)
#define REG_ADDR_DMA1CNT     (REG_BASE + REG_OFFSET_DMA1CNT)
#define REG_ADDR_DMA1CNT_H   (REG_BASE + REG_OFFSET_DMA1CNT_H)
#define REG_ADDR_TM0CNT_L    (REG_BASE + REG_OFFSET_TM0CNT_L)
#define REG_ADDR_TM0CNT_H    (REG_BASE + REG_OFFSET_TM0CNT_H)
#define REG_NR10        (*(reg_u8  *)REG_ADDR_NR10)
#define REG_NR11        (*(reg_u8  *)REG_ADDR_NR11)
#define REG_NR12        (*(reg_u8  *)REG_ADDR_NR12)
#define REG_NR13        (*(reg_u8  *)REG_ADDR_NR13)
#define REG_NR14        (*(reg_u8  *)REG_ADDR_NR14)
#define REG_NR21        (*(reg_u8  *)REG_ADDR_NR21)
#define REG_NR22        (*(reg_u8  *)REG_ADDR_NR22)
#define REG_NR23        (*(reg_u8  *)REG_ADDR_NR23)
#define REG_NR24        (*(reg_u8  *)REG_ADDR_NR24)
#define REG_NR30        (*(reg_u8  *)REG_ADDR_NR30)
#define REG_NR31        (*(reg_u8  *)REG_ADDR_NR31)
#define REG_NR32        (*(reg_u8  *)REG_ADDR_NR32)
#define REG_NR33        (*(reg_u8  *)REG_ADDR_NR33)
#define REG_NR34        (*(reg_u8  *)REG_ADDR_NR34)
#define REG_NR41        (*(reg_u8  *)REG_ADDR_NR41)
#define REG_NR42        (*(reg_u8  *)REG_ADDR_NR42)
#define REG_NR43        (*(reg_u8  *)REG_ADDR_NR43)
#define REG_NR44        (*(reg_u8  *)REG_ADDR_NR44)
#define REG_SOUNDCNT_L  (*(reg_u16 *)REG_ADDR_SOUNDCNT_L)
#define REG_NR50        (*(reg_u8  *)REG_ADDR_NR50)
#define REG_NR51        (*(reg_u8  *)REG_ADDR_NR51)
#define REG_SOUNDCNT_H  (*(reg_u16 *)REG_ADDR_SOUNDCNT_H)
#define REG_SOUNDCNT_X  (*(reg_u16 *)REG_ADDR_SOUNDCNT_X)
#define REG_SOUNDBIAS_H (*(reg_u8  *)REG_ADDR_SOUNDBIAS_H)
#define REG_WAVE_RAM0   (*(reg_u32 *)REG_ADDR_WAVE_RAM0)
#define REG_WAVE_RAM1   (*(reg_u32 *)REG_ADDR_WAVE_RAM1)
#define REG_WAVE_RAM2   (*(reg_u32 *)REG_ADDR_WAVE_RAM2)
#define REG_WAVE_RAM3   (*(reg_u32 *)REG_ADDR_WAVE_RAM3)
#define REG_FIFO_A      (*(reg_u32 *)REG_ADDR_FIFO_A)
#define REG_DMA1SAD     (*(volatile uintptr_t *)REG_ADDR_DMA1SAD)
#define REG_DMA1DAD     (*(volatile uintptr_t *)REG_ADDR_DMA1DAD)
#define REG_DMA1CNT     (*(reg_u32 *)REG_ADDR_DMA1CNT)
#define REG_DMA1CNT_H   (*(reg_u16 *)REG_ADDR_DMA1CNT_H)
#define REG_TM0CNT_L    (*(reg_u16 *)REG_ADDR_TM0CNT_L)
#define REG_TM0CNT_H    (*(reg_u16 *)REG_ADDR_TM0CNT_H)
#define SOUND_A_MIX_FULL      0x0004
#define SOUND_ALL_MIX_FULL    0x000E
#define SOUND_A_RIGHT_OUTPUT  0x0100
#define SOUND_A_LEFT_OUTPUT   0x0200
#define SOUND_A_TIMER_0       0x0000
#define SOUND_A_FIFO_RESET    0x0800
#define SOUND_1_ON          0x0001
#define SOUND_2_ON          0x0002
#define SOUND_3_ON          0x0004
#define SOUND_4_ON          0x0008
#define SOUND_MASTER_ENABLE 0x0080
#define DMA_DEST_FIXED    0x0040
#define DMA_SRC_INC       0x0000
#define DMA_REPEAT        0x0200
#define DMA_32BIT         0x0400
#define DMA_START_NOW     0x0000
#define DMA_START_SPECIAL 0x3000
#define DMA_ENABLE        0x8000
#define TIMER_1CLK        0x00
#define TIMER_ENABLE      0x80
#define CPU_SET_SRC_FIXED 0x01000000
void CpuSet(const void *src, void *dest, u32 control);
#define CPU_FILL(value, dest, size, bit)                                          \
{                                                                                 \
    vu##bit tmp = (vu##bit)(value);                                               \
    CpuSet((void *)&tmp,                                                          \
           dest,                                                                  \
           CPU_SET_##bit##BIT | CPU_SET_SRC_FIXED | ((size)/(bit/8) & 0x1FFFFF)); \
}
#define CpuFill32(value, dest, size) CPU_FILL(value, dest, size, 32)
#define CPU_COPY(src, dest, size, bit) CpuSet(src, dest, CPU_SET_##bit##BIT | ((size)/(bit/8) & 0x1FFFFF))
#define CpuCopy32(src, dest, size) CPU_COPY(src, dest, size, 32)

#endif
