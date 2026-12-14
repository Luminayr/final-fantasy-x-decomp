int func_002DA610(int, int);
int func_002DBF78(int address, int mode, int timeout);
void func_002DBA28(void *address, int memory);

void func_01B03430(void *p)
{
    while (func_002DA610(1, 0) & 0x10) {}
    func_002DBF78(0x1000A000, 0, 0);
    func_002DBA28((void *)0x1000A000, ((unsigned int)p | 0x80000000));
}
