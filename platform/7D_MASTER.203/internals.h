/**
 * Camera internals for 7D 2.0.3 master
 */

/** Master core of the 7D: DIGIC IV, part of a dual DIGIC setup */
#define CONFIG_DIGIC_IV
#define CONFIG_DUAL_DIGIC

#undef CONFIG_AUTOBACKUP_ROM // it will run on slave

#define CONFIG_STATE_OBJECT_HOOKS

// Not sure what we need here, I'll leave it up to g3gg0.

#define NO_MALLOC_REDIRECT
