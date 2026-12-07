/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2021-2024, Arm Limited. All rights reserved.
 */

#ifndef PLATFORM_CONFIG_H
#define PLATFORM_CONFIG_H

#include <mm/generic_ram_layout.h>

/* Make stacks aligned to data cache line length */
#define STACK_ALIGNMENT		64

#ifndef CFG_CORE_SEL2_SPMC
#define GIC_BASE		0x30000000
#define GICD_OFFSET		0x0
#define GICC_OFFSET		0x0
#endif

#define UART1_BASE		0x2A410000

#define CONSOLE_UART_BASE	UART1_BASE

#define DRAM0_BASE		0x80000000
#define DRAM0_SIZE		0x79000000

#define TZCDRAM_BASE		0xff000000
#define TZCDRAM_SIZE		0x01000000

#ifdef GIC_BASE
#define GICD_BASE		(GIC_BASE + GICD_OFFSET)
#define GICC_BASE		(GIC_BASE + GICC_OFFSET)
#endif

#define CONSOLE_UART_BAUDRATE	38400
#if defined(PLATFORM_FLAVOR_tc4)
#define CONSOLE_UART_CLK_IN_HZ	4000000
#else
#define CONSOLE_UART_CLK_IN_HZ	3750000
#endif

#endif /* PLATFORM_CONFIG_H */
