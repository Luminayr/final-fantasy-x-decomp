/* One function shared by containers 09487, 09730: the includer defines SHARED_FN and declares the types and externs. */
int SHARED_FN(Slot80 *p)
{
    float s;

    func_002DD0B0(&p->pose.position.x, D_01B00A00);
    {
        float y = D_01B0075C;
        s = D_01B00748 * D_01B00758;
        p->pose.position.y += y;
        p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = s;
        p->pose.scale[3] = 1.0f;
    }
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
        func_00267658(p, 0x1000, D_01B007B0->parts[2], 1);
    }
    if (D_01B00AA4 != 0) {
        if (FadeParticleAlpha(p, 0x88) <= 0) {
            return 0;
        }
    }
    return 1;
}
