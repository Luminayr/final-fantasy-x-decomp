/* One function shared by containers 09710, 09710: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(Slot80 *p)
{
    float m[4][4];

    if (p - SHARED_S1 == 0) {
        func_01B01628(m, D_01B012C8, D_01B007B8, p->pose.scale[0]);
    } else {
        func_01B01628(m, D_01B012C4, D_01B007BC, p->pose.scale[0]);
    }
    func_002DD0C0(&D_006A3930, m);
    func_002DCE38(&D_006A39B0, &D_006A3970, &D_006A3930);
    func_002DCE38(&D_006A3AB0, &D_006A3A70, &D_006A39B0);
    D_006A3924 = &D_01B00808;
    if (func_00267FA0(p, PARTICLE_STEP_CALLBACKS) != 0) {
        D_006A3924 = &D_01B00808;
        func_00267530(p);
        D_006A3924 = &D_01B00808;
        func_00267658(p, 0x1000, D_01B00800->parts[13], 1);
    }
    return 1;
}
