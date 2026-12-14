#include "common.h"

extern int D_01B1D4AC;
extern unsigned char D_01B0C9A0[];
extern int D_006A3BCC;
void func_01B044C8(void *);
void func_01B053B8(void);
void func_01B058A0(void);

void func_01B06608(void *arg0, void *arg1)
{
    D_006A3BCC = D_01B1D4AC;
    func_01B044C8(D_01B0C9A0);
    func_01B053B8();
    func_01B058A0();
}
