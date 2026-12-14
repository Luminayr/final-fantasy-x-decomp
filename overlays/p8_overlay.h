#ifndef FFX_P8_OVERLAY_H
#define FFX_P8_OVERLAY_H

/* Package p8: shared Ch/Ms/ppp helpers linked next to ovl_09053_pool in ~215 containers. */

#include "p8_types.h"

extern P8Targets D_01B005A0;
extern P8PppMgr *D_006A3924;
extern P8Mtx D_006A3930;
extern P8Mtx D_006A3970;
extern P8Mtx D_006A39B0;
extern P8Mtx D_006A3A70;
extern P8Mtx D_006A3AB0;
extern P8Vec D_006A3BB0;
extern int D_006A3BC8;
extern void *D_006A3BCC;

void _pppAllFreePObject(P8PObj *o);
void _pppStartPart(P8PObj *o, int a1, void *pdt, int a3);
void _pppInitData(P8PppCfg *cfg, void *data);
void pppInitEnv(P8PppMgr *mgr, P8PppCfg *cfg, void *buf, int size);
int _pppRunPart(P8PObj *o, int stride);
void func_00268610(P8PObj *o, void *a1, P8PObj *a2);
void func_002DCE08(P8Vec *out, P8Mtx *m, P8Vec *v);
void func_002DCE38(P8Mtx *dst, P8Mtx *a, P8Mtx *b);
void func_002DD0C0(P8Mtx *dst, P8Mtx *src);
void func_002DD128(P8Mtx *m);
void func_002DD1C8(P8Mtx *dst, P8Mtx *src, float a);
void func_002DD270(P8Mtx *dst, P8Mtx *src, float a);
void func_002DD318(P8Mtx *dst, P8Mtx *src, float a);
void func_002DD3C0(P8Mtx *dst, P8Mtx *src, P8Vec *rot);
void func_002DD948(P8Vec *dst, P8Vec *src);
void func_002DD998(P8Vec *out, P8Vec *v, float s);

/* ovl_09053_pool.c */
void func_01B04750(P8List *list);
int func_01B047E8(P8List *list, void *val);
int func_01B04948(P8List *list, void *val);
void func_01B04A78(P8List *list);
void *func_01B04AD8(P8List *list);

#endif /* FFX_P8_OVERLAY_H */
