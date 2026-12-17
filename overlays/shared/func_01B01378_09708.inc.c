/* One function shared by containers 09708, 09709, 09710: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(Slot80 *p)
{
    SHARED_S1(SHARED_S2, SHARED_S3);
    D_006A3924 = &SHARED_S4;
    func_00267658(p, 0x1000, SHARED_S5->parts[5], 1);
    p->pose.position.x = 0.0f;
    p->pose.position.y = 0.0f;
    p->pose.position.z = 0.0f;
    p->pose.position.w = 1.0f;
    p->pose.angles[0] = 0;
    p->pose.angles[1] = 0;
    p->pose.angles[2] = 0;
    p->pose.angles[3] = 1;
    p->pose.scale[2] = p->pose.scale[1] = p->pose.scale[0] = 0.0599999987f;
    p->pose.scale[3] = 1.0f;
    return 1;
}
