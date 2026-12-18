#include "common.h"

#include "ovl_resident.h"

extern int func_00298E78(int *);


void func_01B047C8(void)
{
    int buf[256];
    int n = func_00298E78(buf);
    int i;
    for (i = 0; i < n; i++) {
        func_00110718(buf[i], 1);
    }
}

void func_01B04820(void)
{
    int buf[256];
    int n = func_00298E78(buf);
    int i;
    for (i = 0; i < n; i++) {
        func_00110718(buf[i], 0);
    }
}
