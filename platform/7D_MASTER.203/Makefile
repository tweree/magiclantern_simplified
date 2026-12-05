# Makefile for the 7D master DIGIC (7D_MASTER.203)
#
# The 7D has two DIGIC IV cores.  ML normally runs on the slave
# (platform/7D.203), but some features (bitrate / GOP hacks, vignetting
# correction, ...) need a small helper running on the master core,
# which ML talks to via RPC (src/ml_rpc.c).
#
# This is a deliberately small, standalone build: it does not use the
# full object list from platform/Makefile, it only links the boot code,
# the RPC handler and what those need.  The output is
# build/magiclantern.bin, linked to run at RESTARTSTART on the master.
#
# NB: the master does not load autoexec.bin.  Getting this binary
# onto the master needs a separate loader (historically a combined
# slave+master FIR built with build_fir7.py, which is not in this repo).
# See README.md in this directory.

MODEL = 7D_MASTER
FW_VERSION = 203
MODEL_DIR = $(MODEL).$(FW_VERSION)

TOP_DIR = ../..
SRC_DIR = $(TOP_DIR)/src
BUILD_DIR = build
PLATFORM_DIR = $(TOP_DIR)/platform

MAIN_FIRMWARE_ADDR = 0xFF810000
PLATFORM_ARCH = armv5te

# master DryOS memory map: AllocMem / bss end is moved down to 0xC80000
# by HIJACK_CACHE_HACK_BSS_END_INSTR (MOV R1, #0xC80000), see consts.h
RESTARTSTART = 0xC80100

CONFIG_DEBUGMSG = 0

include $(TOP_DIR)/Makefile.globals
include $(DEPS)

CFLAGS += \
    -march=$(PLATFORM_ARCH) \
    -I$(PLATFORM_DIR)/$(MODEL_DIR) \
    -I$(PLATFORM_DIR)/$(MODEL_DIR)/include \
    -DCONFIG_$(MODEL)=1 \
    -DCONFIG_$(MODEL)_$(FW_VERSION)=1 \
    -DRESTARTSTART=$(RESTARTSTART) \
    -DMAIN_FIRMWARE_ADDR=$(MAIN_FIRMWARE_ADDR) \
    -DCAMERA_MODEL=\"$(MODEL)\" \
    -DCONFIG_FW_VERSION=$(FW_VERSION) \
    -DCURRENT_CAMERA_SIGNATURE=SIG_$(MODEL)_$(FW_VERSION)

INCLUDE_ARGS = -I. -Iinclude -Ibuild -I$(SRC_DIR)

# entry.o must be the first object: _start lives there and jumps
# to copy_and_restart() (defined in master_boot.c).
ML_OBJS = \
    $(BUILD_DIR)/entry.o \
    $(BUILD_DIR)/master_boot.o \
    $(BUILD_DIR)/stubs.o \
    $(BUILD_DIR)/ml_rpc.o \
    $(BUILD_DIR)/cache_hacks.o \
    $(BUILD_DIR)/state-object.o

NEWLIB_OBJS = \
    $(BUILD_DIR)/lib_a-memcpy.o \
    $(BUILD_DIR)/lib_a-memcpy-stub.o \
    $(BUILD_DIR)/lib_a-memset.o

ML_LIBC = $(BUILD_DIR)/newlib-libc.a $(BUILD_DIR)/gcc-libgcc.a

.DEFAULT_GOAL := $(BUILD_DIR)/magiclantern.bin

$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CDEPS_FLAGS) -c -o $@ $< $(INCLUDE_ARGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CDEPS_FLAGS) -c -o $@ $< $(INCLUDE_ARGS)

$(BUILD_DIR)/stubs.o: stubs.S | $(BUILD_DIR)
	$(CC) -I$(TOP_DIR)/include -c -o $@ $<

$(BUILD_DIR)/entry.o: $(SRC_DIR)/entry.S | $(BUILD_DIR)
	$(CC) -I$(TOP_DIR)/include -c -o $@ $<

$(BUILD_DIR)/magiclantern.lds: $(SRC_DIR)/magiclantern.lds.S | $(BUILD_DIR)
	$(CC) -E $(CFLAGS) $< | $(GREP) -v '^#' > $@.tmp
	$(MV) $@.tmp $@

$(NEWLIB_OBJS): $(NEWLIB_LIBC_A) | $(BUILD_DIR)
	$(AR) x $? $(notdir $(NEWLIB_OBJS)) --output $(BUILD_DIR)

$(BUILD_DIR)/newlib-libc.a: $(NEWLIB_OBJS) | $(BUILD_DIR)
	$(AR) cr $@ $^

$(BUILD_DIR)/gcc-libgcc.a: $(ARM_LIBGCC_A) | $(BUILD_DIR)
	$(CP) $^ $@

$(BUILD_DIR)/magiclantern: $(BUILD_DIR)/magiclantern.lds $(ML_OBJS) $(ML_LIBC) | $(BUILD_DIR)
	$(LD) -o $@ -N -T $^ -Map=$(BUILD_DIR)/location.map

$(BUILD_DIR)/magiclantern.bin: $(BUILD_DIR)/magiclantern | $(BUILD_DIR)
	$(OBJCOPY) -O binary $< $@
	$(STAT_CMD) $@

clean:
	@rm -rf -- $(BUILD_DIR) ||:

.PHONY: clean
