// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 */

#ifdef CFG_TC3_MHU_V3_TEST
#include <stdint.h>
#include <string_ext.h>
#include <tee_api_types.h>
#include <trace.h>
#include <util.h>
#include "tc3_rse_comms.h"
#include "crypto_request.h"
#endif

#include <arm.h>
#include <console.h>
#include <drivers/gic.h>
#include <drivers/pl011.h>
#include <initcall.h>
#include <kernel/boot.h>
#include <kernel/misc.h>
#include <kernel/panic.h>

#include <mm/core_mmu.h>
#include <platform_config.h>

static struct pl011_data console_data __nex_bss;

register_phys_mem_pgdir(MEM_AREA_IO_SEC, CONSOLE_UART_BASE, PL011_REG_SIZE);
#ifndef CFG_CORE_SEL2_SPMC
register_phys_mem_pgdir(MEM_AREA_IO_SEC, GICD_BASE, GIC_DIST_REG_SIZE);
#endif

register_ddr(DRAM0_BASE, DRAM0_SIZE);

#ifndef CFG_CORE_SEL2_SPMC
void boot_primary_init_intc(void)
{
	gic_init(GIC_BASE + GICC_OFFSET, GIC_BASE + GICC_OFFSET);
}
#endif

void plat_console_init(void)
{
	pl011_init(&console_data, CONSOLE_UART_BASE, CONSOLE_UART_CLK_IN_HZ,
		   CONSOLE_UART_BAUDRATE);
	register_serial_console(&console_data.chip);
}

#ifdef CFG_TC3_MHU_V3_TEST

#define TC3_RSE_TEST_HANDLE       0x40000100U
#define TC3_RSE_TEST_IPC_CALL     0
#define TC3_RSE_TEST_RANDOM_SIZE  32

static TEE_Result tc3_rse_test(void)
{
	TEE_Result res = TEE_SUCCESS;
	int32_t psa_status = -1;
	uint8_t random[TC3_RSE_TEST_RANDOM_SIZE] __aligned(4) = { 0 };
	size_t len = sizeof(random);

	IMSG("================================");
	IMSG("TC3 OP-TEE RSE TEST START");
	IMSG("Crypto request size=%zu", sizeof(crypto_request));

	res = tc3_rse_psa_call(TC3_RSE_TEST_HANDLE,
			       TC3_RSE_TEST_IPC_CALL,
			       crypto_request,
			       sizeof(crypto_request),
			       random, &len, &psa_status);

	if (res != TEE_SUCCESS) {
		EMSG("RSE transport failed: %#x", res);
		goto out;
	}

	if (psa_status != 0) {
		EMSG("RSE Crypto service failed: %d", psa_status);
		goto out;
	}

	if (len != TC3_RSE_TEST_RANDOM_SIZE) {
		EMSG("RSE unexpected random size: %zu", len);
		goto out;
	}

	IMSG("RSE returned %zu random bytes", len);
	IMSG("OP-TEE -> MHU -> RSE: PASS");
	IMSG("TC3 OP-TEE RSE TEST SUCCESS");

out:
	memzero_explicit(random, sizeof(random));

	IMSG("================================");

	return TEE_SUCCESS;
}

driver_init_late(tc3_rse_test);

#endif /* CFG_TC3_MHU_V3_TEST */
