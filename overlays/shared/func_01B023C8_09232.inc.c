/* One function shared by containers 09232, 09734: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(void)
{
    if (D_01B007DC == 0) {
        return 0;
    }
    D_006A3BC4 = 0;
    if (Sg_GetCurExecFrames() == 0) {
        D_006A3BC4 = 1;
    }
    D_006A3924 = SHARED_S1;
    func_001AACA0(D_006A3A70);
    func_001A9EE0(D_006A3970);
    D_006A3BCC = D_01B007E4;
    if (SHARED_S2(SHARED_S3) == 0) {
        MsEffectTerminate(D_01B007F0);
        return 1;
    }
    SHARED_S4++;
    return 1;
}
