# 7D master DIGIC helper (7D_MASTER.203)

The EOS 7D (Mark I) has two DIGIC IV cores.  Magic Lantern runs on the
**slave** (`platform/7D.203`).  Some work, such as sensor timing, the H.264 encoder,
and LiveView vignetting, is done by the **master**, and ML can only reach
that through RPC (`src/ml_rpc.c`).  The code in this directory is a small
RPC server meant to run on the master.

## Build

    make -C platform/7D_MASTER.203

This produces `build/magiclantern.bin` (about 3 KB, linked for
`RESTARTSTART = 0xC80100`).  The slave build (`platform/7D.203`) builds it
too, so breakage is noticed, but it is **not** put into the zip.

Contents:

- `master_boot.c`: entry (`copy_and_restart`), init task hijack,
  vignetting table receiver
- `ml_rpc.c`: RPC handler (PING, READ, CALL, ENGIO_READ/WRITE,
  CACHE_HACK, ...)
- `cache_hacks.c`: cache_fake/cache_lock for ROM patching on the master
- `state-object.c`: hook for applying vignetting tables (inactive, see below)

## Status / open problems

1. **Loading.**  The master does not load `autoexec.bin`.  Historically
   the master binary was injected by building a combined slave+master FIR
   with `build_fir7.py` (from the separate, unpublished "dumper" tools) and
   Canon's `7D000203.FIR`.  Neither is in this repo, so there is currently
   **no way to run this code on a camera**.  Until there is, the slave
   reports `ml_rpc_available() == 0` and the master-dependent features
   stay disabled ("Master DIGiC hacks not available in this release").
2. **Untested.**  Nothing here has been tested on hardware or in QEMU.
   The addresses in `consts.h` / `stubs.S` come from the original port.
3. **No LV_STATE for master.**  `state-object.c` only hooks state
   objects whose address is defined in `consts.h`.  None are defined for
   the master, so `vignetting_correction_apply_lvmgr()` is never called.
   Finding `LV_STATE` needs a dump of the master ROM (0xFF810000...).
4. `master_isr_log` (128 KB in .bss) is only used by the commented-out
   `pre_isr_hook = isrlog` debug code.

Possible ways forward: (a) recreate an FIR builder for dual-DIGIC
updates, or (b) load the binary at runtime from the slave via
`BulkOutIPCTransfer` (already used in `src/bitrate.c` to write master RAM)
plus a way to make the master jump to it.  Both need the master ROM and
testing on a real 7D.
