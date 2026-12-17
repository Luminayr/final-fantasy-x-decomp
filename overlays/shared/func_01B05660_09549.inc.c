/* One function shared by containers 09549, 09549: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(void)
{
    D_006A3924 = &D_01B004C0;
    BindParticleResources(&D_01B004C0, D_01B004BC);
    func_001AACA0(&D_006A3A70);
    func_001A9EE0(&D_006A3970);
    SHARED_S1.pose.position.x = SHARED_S2[0];
    SHARED_S1.pose.position.y = SHARED_S2[1];
    SHARED_S1.pose.position.z = SHARED_S2[2];
    func_002675B0(&SHARED_S1);
    func_002DCE38(&D_006A39B0, &D_006A3970, &D_006A3930);
    func_002DCE38(&D_006A3AB0, &D_006A3A70, &D_006A39B0);
    D_006A3924 = &D_01B004C0;
    func_00267FA0(&SHARED_S1, PARTICLE_STEP_CALLBACKS);
    return 1;
}
