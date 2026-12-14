#include "scene.h"

extern u8 D_01B07A10[];
void func_01B01AB8(int);
void func_01B01C28(void);
void func_002B22F8(int, int);
void op_oef2_set2(void *);
int func_002D02E8(void *, unsigned short, unsigned short, int);
int func_002944B0(void *, u16, u16, int);

int func_01B00730(int id)
{
    D_01B02C40 = id;
    func_01B00A30(id);
    func_01B01A68();
    func_01B01C28();
    func_01B025D0();
    func_002B22F8(0x3400, 0x800);
    op_oef2_set2(D_01B07A10);
    func_002D02E8(D_01B07A10, 0, 1000, 1);
    func_002944B0(D_01B07A10, 0, 1000, 1);
    D_01B02C44 = 0;
    return 0;
}

int func_01B007B8(int a)
{
    func_01B01A90();
    func_01B01AB8(0);
    return func_01B008D8(a);
}
