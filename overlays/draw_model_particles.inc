    particle = scene->emitter.particles;
    for (i = 0; i < 18; i++, particle++) {
        entry = MESH_MODEL_ENTRY(MESH_MODEL_TABLE, i + MESH_FIRST_MODEL);
        func_002DD128(&mtx[0][0]);
        MESH_ROTATE(&mtx[0][0], particle->angles);
        func_002DCE38(&mtx[0][0], scene->emitter.matrix[0], &mtx[0][0]);
        /* Compensate for rotation about the mesh centroid before applying displacement. */
        func_002DCE08(rotatedCenter, &mtx[0][0], particle->offset);
        func_002DCE08(mtx[3], scene->emitter.matrix[0], particle->offset);

        VU0_LQC2(1, 0, mtx[3]);
        VU0_LQC2(2, 0, rotatedCenter);
        VU0_OP("vsub.xyz $vf1, $vf1, $vf2");
        VU0_SQC2(1, 0, mtx[3]);

        func_002DD998(mtx[3], mtx[3], 0.045f);

        VU0_LQC2(1, 0, mtx[3]);
        VU0_LQC2(2, 0, scene->emitter.position);
        VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
        VU0_SQC2(1, 0, mtx[3]);

        displacement = particle->position;
        VU0_LQC2(1, 0, mtx[3]);
        VU0_LQC2(2, 0, displacement);
        VU0_OP("vadd.xyz $vf1, $vf1, $vf2");
        VU0_SQC2(1, 0, mtx[3]);

        MESH_SCALE(&mtx[0][0], 0.045f);
        MESH_DRAW(entry->model, &mtx[0][0]);
    }
