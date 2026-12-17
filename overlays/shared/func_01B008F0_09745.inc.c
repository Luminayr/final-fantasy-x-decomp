/* One function shared by containers 09745, 09746, 09747: the includer defines SHARED_FN and declares the types and externs. */
int SHARED_FN(void)
{
    if (D_01B004F0 == 0) {
        if (func_0029B830(D_01B00B40) != 0) {
            return 0;
        }
        D_01B004F0++;
    }
    if (D_01B004F4 == 0) {
        D_01B004F4 = 1;
        MsEffectReady(D_01B00B40, 1);
    }
    if (D_01B004F8 == 0) {
        if (MsEffectMotionLevel(D_01B00B40) <= 0) {
            return 0;
        }
        D_01B004F8++;
    }
    if (D_01D00C00 < 0) {
        if ((MsGetChrMotionSignal(D_01B00B40) & 1) == 0) {
            return 0;
        }
        func_001C5E90(D_01B00B40, -5, 0);
        D_01D00C00 = 0;
        op_oef2_se_on(D_01B00B44, 64, 256);
    }
    func_002A3BD8(D_01D00C10, D_01D00C30);
    func_01B008A0(D_01D00C10, D_01D00C30, D_01D00C00, 0, 15, 0, 64);
    func_01B008A0(D_01D00C10, D_01D00C30, D_01D00C00, 15, 30, 64, 0);
    return 0;
}
