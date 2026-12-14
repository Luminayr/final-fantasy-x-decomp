#include "particle_step.h"
#include "particle_runtime.h"

extern int D_01B00458;
extern HeapCfg *D_01B00474;
extern HeapMgr D_01B00478;
extern Slot80 D_01B00530;
extern float D_01B00BD0[4];
extern char D_01B02B38[];

extern u8 D_006A3930;
extern u8 D_006A3970;
extern u8 D_006A39B0;
extern u8 D_006A3A70;
extern u8 D_006A3AB0;

extern int func_01B01EB0(char *, ...);
extern void func_001A9EE0(void *);
extern void func_001AACA0(void *);
extern void func_002675B0(void *);
extern void func_002DCE38(void *, void *, void *);

int func_01B014E8(void)
{
    func_01B01EB0(D_01B02B38, D_01B00458);
    D_006A3924 = &D_01B00478;
    func_00267658(&D_01B00530, 0x1000, D_01B00474->parts[0], 1);
    {
        float f1;
        float f0;
        float f3;
        /* DEBT(REG): Keep f2 in $f2 to avoid a register copy during setup. */
        register float f2 __asm__("$f2");
        /* DEBT(REG): Keep f4 in $f4 to avoid an extra move. */
        register float f4 __asm__("$f4");
        float *bd0;
        /* DEBT(REG): Keep one in $4 to avoid a register copy during setup. */
        register int one __asm__("$4");
        int ret;

        f1 = 1.0f;
        /* DEBT(ORDER): Keep f1 live across this instruction boundary. */
        __asm__("" : "+f"(f1));
        bd0 = D_01B00BD0;
        f0 = 0.3125f;
        /* DEBT(ORDER): Keep f0, f1 live across this instruction boundary. */
        __asm__("" : "+f"(f0) : "f"(f1));
        /* DEBT(ORDER): Keep bd0, f0 live across this instruction boundary. */
        __asm__("" : "+r"(bd0) : "f"(f0));
        f3 = -154.371979f;
        one = 1;
        /* DEBT(ORDER): Keep one, f3 live across this instruction boundary. */
        __asm__("" : "+r"(one) : "f"(f3));
        bd0[3] = f1;
        ret = 1;
        f2 = 16.6666718f;
        /* DEBT(ORDER): Keep f2, ret live across the preceding stores. */
        __asm__("" : "+f"(f2), "+r"(ret) : "r"(one), "m"(bd0[3]));
        D_01B00530.pose.position.z = f3;
        D_01B00530.pose.scale[2] = f0;
        /* DEBT(ORDER): Keep f2, f1 live across the preceding stores. */
        __asm__("" : "+f"(f2), "+f"(f1), "+f"(f0) : "m"(D_01B00530.pose.position.z), "m"(D_01B00530.pose.scale[2]) : "$f4");
        f4 = -40.2568626f;
        /* DEBT(ORDER): Keep f4, f2 live across the preceding stores. */
        __asm__("" : "+f"(f4) : "f"(f2), "m"(D_01B00530.pose.position.z), "m"(D_01B00530.pose.scale[2]));
        D_01B00BD0[0] = f2;
        /* DEBT(ORDER): Keep f2, D_01B00BD0[0] live across the preceding stores. */
        __asm__("" : "+f"(f2) : "m"(D_01B00BD0[0]));
        D_01B00530.pose.position.x = f2;
        /* DEBT(ORDER): Keep f4, D_01B00530.pose.position.x live across the preceding stores. */
        __asm__("" : "+f"(f4) : "m"(D_01B00530.pose.position.x));
        D_01B00530.pose.position.y = f4;
        /* DEBT(ORDER): Keep f1, f0 live across the preceding stores. */
        __asm__("" : "+f"(f1), "+f"(f0) : "m"(D_01B00530.pose.position.y), "m"(D_01B00530.pose.position.x));
        D_01B00530.pose.position.w = f1;
        D_01B00530.pose.scale[0] = f0;
        /* DEBT(ORDER): Keep f0, f1 live across the preceding stores. */
        __asm__("" : "+f"(f0), "+f"(f1) : "m"(D_01B00530.pose.position.w), "m"(D_01B00530.pose.scale[0]));
        D_01B00530.pose.scale[1] = f0;
        D_01B00530.pose.scale[3] = f1;
        /* DEBT(ORDER): Keep one, D_01B00530.pose.scale[1] live across the preceding stores. */
        __asm__("" : "+r"(one) : "m"(D_01B00530.pose.scale[1]), "m"(D_01B00530.pose.scale[3]));
        D_01B00530.pose.angles[3] = one;
        D_01B00530.pose.angles[0] = 0;
        D_01B00530.pose.angles[1] = 0;
        D_01B00530.pose.angles[2] = 0;
        /* DEBT(ORDER): Keep f3, D_01B00530.pose.angles[0] live across the preceding stores. */
        __asm__("" : "+f"(f3) : "m"(D_01B00530.pose.angles[0]), "m"(D_01B00530.pose.angles[1]), "m"(D_01B00530.pose.angles[2]));
        bd0[2] = f3;
        bd0[1] = f4;
        return ret;
    }
}

int func_01B015D8(void)
{
    D_006A3924 = &D_01B00478;
    func_001AACA0(&D_006A3A70);
    func_001A9EE0(&D_006A3970);
    func_002675B0(&D_01B00530);
    func_002DCE38(&D_006A39B0, &D_006A3970, &D_006A3930);
    func_002DCE38(&D_006A3AB0, &D_006A3A70, &D_006A39B0);
    D_006A3924 = &D_01B00478;
    func_00267FA0(&D_01B00530, PARTICLE_STEP_CALLBACKS);
    return 1;
}
