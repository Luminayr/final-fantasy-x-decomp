/* One function shared by containers 09428, 09465, 09579: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(W3Task *t)
{
    RcefObj *o = (RcefObj *)t;
    int chr = D_00313CB0.targets[t->frame[t->sp].count];
    func_001A4288(1);
    func_001A13A0(o, chr, 6);
    func_001A1420(o, 0x10);
    o->scale[0] = 0.18f;
    o->scale[1] = 0.18f;
    o->scale[2] = 0.18f;
    o->scale[3] = 0.0f;
    func_0019FFD0(&D_00313CB0, o, 0, 0);
    func_001A1D08(t, SHARED_S1);
    func_001A1D50(t, func_001A20D8);
}
