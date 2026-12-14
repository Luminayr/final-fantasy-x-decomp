#ifndef FFX_SCRIPT_SLOT_H
#define FFX_SCRIPT_SLOT_H

struct ScriptWork;

/* func_0026ABD8 dispatches the active particle table by callbackIndex. */
typedef void (*ScriptSlotCallback)(struct ScriptWork *base, int arg);
extern ScriptSlotCallback *D_006A3BC8;

#endif
