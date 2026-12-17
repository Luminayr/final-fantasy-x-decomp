/* One function shared by containers 09044, 09065, 09168, 09169, 09192, 09198, 09214, 09327, 09335, 09466, 09613, 09651, 09652, 09750, 09754: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
int SHARED_FN(V6HeapOwner *o)
{
    Slot80 *s = o->slot;
    HeapCfg *c = o->u.cfg;
    HeapMgr *m = &SHARED_S1;
    int r;

    D_006A3924 = m;
    BindParticleResources(m, c);
    r = _pppRunPart(s, PARTICLE_STEP_CALLBACKS);
    if (r != 0) {
        D_006A3924 = m;
        SHARED_S2[s->slotIndex] = 0;
        _pppAllFreePObject(s);
    }
    return r;
}
