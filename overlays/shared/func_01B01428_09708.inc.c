/* One function shared by containers 09708, 09710: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(Slot80 *p)
{
    float m[4][4];

    if (p - SHARED_S1 == 0) {
        SHARED_S2(m, SHARED_S3, SHARED_S4, p->pose.scale[0]);
    } else {
        SHARED_S2(m, SHARED_S5, SHARED_S6, p->pose.scale[0]);
    }
    func_002DD0C0(&D_006A3930, m);
    func_002DCE38(&D_006A39B0, &D_006A3970, &D_006A3930);
    func_002DCE38(&D_006A3AB0, &D_006A3A70, &D_006A39B0);
    D_006A3924 = &SHARED_S7;
    if (func_00267FA0(p, PARTICLE_STEP_CALLBACKS) != 0) {
        D_006A3924 = &SHARED_S7;
        func_00267530(p);
        D_006A3924 = &SHARED_S7;
        func_00267658(p, 0x1000, SHARED_S8->parts[5], 1);
    }
    return 1;
}
