/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Leo Kuroshita (@kurogedelic), Hügelton Instruments */
/* Felucca memory map.
 * Code + constants execute in place from XIP (app.bin offset 0 = 0x02000120).
 * 0x01C00000..0x01C06000 holds .ram_text (code that must run while the flash
 * is busy: the flash driver); 0x01C06000..0x01C08000 stays for RAM-run debug.
 * RAM  : .data/.bss (96 KiB)
 * POOL : big zero-initialised buffers (FX lines, canvases), section .pool
 * STACKS with 256-byte guard bands; NOINIT survives resets and UBOOT entry.
 * 0x01C7FD50.. is reserved: boot_info, boot-state mailbox, vector table. */
MEMORY
{
    XIP    (rx)  : ORIGIN = 0x02000120, LENGTH = 0x8DFBC
    RAMTEXT (rwx): ORIGIN = 0x01C00000, LENGTH = 0x6000
    RAM    (rwx) : ORIGIN = 0x01C08000, LENGTH = 96K
    POOL   (rw)  : ORIGIN = 0x01C20000, LENGTH = 0x54000
    NOINIT (rw)  : ORIGIN = 0x01C7C000, LENGTH = 0x3D50
}
SECTIONS
{
    /* What runs for every block of sound lies together: the flash cache is 32 KB (4 ways of 8 KB assumed), and pieces far apart
     * push each other out of it (a singer in SWARAM waited 53 % more often when the songs moved them; tests/emu_test.py 46.6). The group is
     * larger than the cache, so the peak still moves a few points, 77 to 82 %, with the size of the code after it. */
    .text : { KEEP(*(.text.crt0))
        *(.text.vx_render) *(.text.cm_render) *(.text.lead) *(.text.bow) *(.text.schedule)
        *(.text.up_tick) *(.text.up_run) *(.text.raga_gamaka_at) *(.text.raga_note) *(.text.raga_can) *(.text.acc_hz)
        *(.text.lead_cents) *(.text.song_diff) *(.text.fm1_alnk0_irq)
        *(.text.fm_expf) *(.text.raga_*) *(.text.fm_*)
        *(.text.acc_cents) *(.text.vx_acc_on) *(.text.vx_acc_pitch) *(.text.fm1_timer5_irq) *(.text.log_op) *(.text.stroke)
        /* then the rest of the sound code with its own tables, so that songs and pictures growing cannot move them apart */
        *dsp_voices.o(.text* .rodata .rodata.*) *dsp_cm.o(.text* .rodata.cst*) *dsp_raga.o(.text* .rodata .rodata.*)
        *dsp_composer.o(.text*) *dsp_tala.o(.text* .rodata .rodata.*)
        *(.text*) *(.rodata*) *(.far_text) . = ALIGN(4); _etext = .; } > XIP
    .ram_text : { _rt_start = .; KEEP(*(.ram_text*)) . = ALIGN(4); _rt_end = .; } > RAMTEXT AT > XIP
    _rt_load = LOADADDR(.ram_text);
    .data : { . = ALIGN(4); _data_start = .; *(.data*) *(.sdata*) . = ALIGN(4); _data_end = .; } > RAM AT > XIP
    _data_load = LOADADDR(.data);
    .bss (NOLOAD) : { _bss_start = .; *(.bss*) *(.sbss*) *(COMMON) . = ALIGN(4); _bss_end = .; } > RAM
    .pool (NOLOAD) : { _pool_start = .; *(.pool*) . = ALIGN(4); _pool_end = .; } > POOL
    .noinit (NOLOAD) : { *(.noinit*) } > NOINIT
    _guard0 = 0x01C74000; _ustack_lo = 0x01C74100; _ustack_top = 0x01C7A000;
    _guard1 = 0x01C7A000; _sstack_lo = 0x01C7A100; _sstack_top = 0x01C7C000;
    /DISCARD/ : { *(.comment) *(.note*) }
}
