/* One function shared by containers 09748, 09749: the includer defines SHARED_FN and SHARED_S*, the overlay symbols it uses, and declares the types and externs. */
void SHARED_FN(OefParticleSlot *o)
{
    if (o->effect.enabled != 0) {
        pppSetMatrix(&o->effect);
        func_002DCE38(D_006A39B0, D_006A3970, D_006A3930);
        func_002DCE38(D_006A3AB0, D_006A3A70, D_006A39B0);
        D_006A3924 = &SHARED_S1;
        if (_pppRunPart(&o->effect, PARTICLE_STEP_CALLBACKS) != 0) {
            o->effect.enabled = 0;
        }
    }
}
