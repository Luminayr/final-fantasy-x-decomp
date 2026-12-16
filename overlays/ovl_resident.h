#ifndef OVL_RESIDENT_H
#define OVL_RESIDENT_H

/* Shared prototypes for the most frequently called resident ELF functions in overlays.
 * Uses only standard C89 types so this header can be included before or without common.h. */

/* VU0 / vector and matrix math */
extern void func_002DCE08(void *, void *, void *);
extern void func_002DCE38(void *, void *, void *);
extern void func_002DCE80(void *, void *, void *);
extern void func_002DCEC8(void *, void *);
extern void func_002DCF48(void *, void *);
extern void func_002DD020(void *, void *, void *);
extern void func_002DD038(void *, void *, void *);
extern void func_002DD068(void *, void *, float);
extern void func_002DD0B0(void *, void *);
extern void func_002DD0C0(void *, void *);
extern void func_002DD128(void *);
extern void func_002DD1C8(void *, void *, float);
extern void func_002DD270(void *, void *, float);
extern void func_002DD318(void *, void *, float);
extern void func_002DD998(void *, void *, float);

/* Scalar math, trig, and libc */
extern float func_002B3DB0(float);
extern float func_002B3DF8(float);
extern double func_002E9290(double);
extern float func_002EC440(double);
extern double func_002ED038(float);
extern void *func_002EF0D0(void *, int, int);
extern int func_002EFD78(void);

/* Battle, character, camera, and OEF runtime */
extern void func_00103208(int);
extern void func_001072F8(void *, int, void *);
extern int func_00116068(void);
extern void func_00118098(int, int);
extern int func_0014AA50(int);
extern void func_0014D3F0(int, int, int);
extern void func_001A9EE0(void *);
extern void func_001AACA0(void *);
extern int func_001ACEA0(void);
extern float func_001ACED8(void);
extern int func_001AF358(void);
extern void *func_001B4E58(int);
extern int func_001B5810(int, int);
extern int func_001B6790(int, void *);
extern int func_001C5E90(int, int, int);
extern int func_001CE050(int, int);
extern int func_002944B0(void *, unsigned short, unsigned short, int);
extern int func_0029B830(int);
extern void func_002B22F8(int, int);
extern void func_002B4980(void *);
extern void *func_002B49A0(void *, int, int);
extern int func_002D02E8(void *, unsigned short, unsigned short, int);
extern int func_002DA610(int, int);

extern void MsEffectReady(int, int);
extern int MsEffectMotionLevel(int);
extern void MsEffectTerminate(int);
extern void op_oef2_set2(void *);
extern int Sg_GetCurExecFrames(void);

#endif /* OVL_RESIDENT_H */
