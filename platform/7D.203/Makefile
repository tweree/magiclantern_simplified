MODEL = 7D
FW_VERSION = 203

TOP_DIR = ../..

# 7D loads autoexec.bin to uncached memory, like upstream (and 700D)
AUTOEXEC_BASE = 0x40800000
FIR_BASE = 0x40800120

FIRMWARE_ID = 0x80000250

#CANON_FIR = 7D000203.FIR
MAIN_FIRMWARE_ADDR = 0xFF010000
PLATFORM_ARCH = armv5te

# DryOSmemory map
# RESTARTSTART: ML is placed at the end of the RscMgr memory pool,
# see RSCMGR_MEMORY_PATCH_END in consts.h and boot-d45-ch.c
#
RESTARTSTART = 0x1F800100
ML_BOOT_OBJ = boot-d45-ch.o

# 7D has a dual DIGIC; ml_rpc / ptpbuf talk to the master core.
ML_SRC_EXTRA_OBJS = \
	$(BUILD_DIR)/ml_rpc.o \
	$(BUILD_DIR)/video_hacks.o \
	$(BUILD_DIR)/ptpbuf.o \
	$(BUILD_DIR)/afma.o

include ../Makefile
.DEFAULT_GOAL := $(BUILD_DIR)/cam_complete

# Also build the (small) helper for the master DIGIC, so it keeps
# compiling.  It is not part of the zip: the master does not load
# autoexec.bin, see platform/7D_MASTER.203/README.md
$(BUILD_DIR)/cam_complete: master_build

master_build:
	$(MAKE) -C $(PLATFORM_DIR)/7D_MASTER.203

.PHONY: master_build
