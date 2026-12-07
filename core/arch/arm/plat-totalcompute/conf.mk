MAX_VERS	:= 4
ifeq ($(shell expr $(subst tc,,${PLATFORM_FLAVOR}) \<= $(MAX_VERS)), 0)
$(error error: Unsupported ${PLATFORM_FLAVOR}. Please use tc${MAX_VERS} or lower)
endif

include core/arch/arm/cpu/cortex-armv8-0.mk
platform-debugger-arm := 1

$(call force,CFG_WITH_ARM_TRUSTED_FW,y)
$(call force,CFG_GENERIC_BOOT,y)
ifeq ($(CFG_CORE_SEL2_SPMC),y)
$(call force,CFG_GIC,n)
$(call force,CFG_ARM_GICV3,n)
else
$(call force,CFG_GIC,y)
$(call force,CFG_ARM_GICV3,y)
endif
$(call force,CFG_PL011,y)
$(call force,CFG_PM_STUBS,y)
$(call force,CFG_SECURE_TIME_SOURCE_CNTPCT,y)
$(call force,CFG_ARM64_core,y)

ifeq ($(platform-debugger-arm),1)
# ARM debugger needs this
platform-cflags-debug-info = -gdwarf-2
platform-aflags-debug-info = -gdwarf-2
endif

$(call force,CFG_CORE_ARM64_PA_BITS,40)

CFG_TEE_CORE_NB_CORE = 8

ifeq ($(CFG_CORE_SEL1_SPMC),y)
CFG_TZDRAM_START ?= 0xfd000000
CFG_TZDRAM_SIZE  ?= 0x02000000
else ifeq ($(CFG_CORE_SEL2_SPMC),y)
CFG_TZDRAM_START ?= 0xfd284000
# TZDRAM size 0x1980000 - 0x4000 manifest size
CFG_TZDRAM_SIZE  ?= 0x0197c000
else
CFG_TZDRAM_START ?= 0xff000000
CFG_TZDRAM_SIZE  ?= 0x01000000
endif

CFG_SHMEM_START  ?= 0xf8e00000
CFG_SHMEM_SIZE   ?= 0x00200000

# TC3 MHUv3 driver and RSE communication
CFG_TC3_MHU_V3 ?= n
CFG_TC3_MHU_V3_TEST ?= n

ifeq ($(CFG_TC3_MHU_V3_TEST),y)
ifneq ($(CFG_TC3_MHU_V3),y)
$(error CFG_TC3_MHU_V3_TEST requires CFG_TC3_MHU_V3=y)
endif
endif

ifeq ($(CFG_TC3_MHU_V3),y)
ifneq ($(PLATFORM_FLAVOR),tc3)
$(error CFG_TC3_MHU_V3 is supported only on TC3)
endif
endif
