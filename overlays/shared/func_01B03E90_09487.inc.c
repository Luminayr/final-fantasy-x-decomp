/* One function shared by containers 09487, 09730: the includer defines SHARED_FN and declares the types and externs. */
int SHARED_FN(Slot80 *p)
{
    float v[4];

    func_01B05610(D_01B00AB0, 0, 0, 0, 0.1000000015f, 0.0f);
    func_002DCE08(v, &D_01B00A30, D_01B00AB0);
    func_002DD0B0(&p->pose.position.x, v);
    func_002675B0(p);
    func_002DCE38(&D_006A39B0, &D_006A3970, &D_006A3930);
    func_002DCE38(&D_006A3AB0, &D_006A3A70, &D_006A39B0);
    {
        HeapMgr *h = &D_01B007B8;
        D_006A3924 = h;
    }
    if (func_00267FA0(p, PARTICLE_STEP_CALLBACKS) != 0) {
        {
            HeapMgr *h = &D_01B007B8;
            D_006A3924 = h;
        }
        func_00267530(p);
        {
            HeapMgr *h = &D_01B007B8;
            D_006A3924 = h;
        }
        func_00267658(p, 0x1000, D_01B007B0->parts[3], 1);
    }
    if (D_01B00AA4 != 0) {
        if (FadeParticleAlpha(p, 0x88) <= 0) {
            return 0;
        }
    }
    return 1;
}
