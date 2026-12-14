#include "model_node.h"

extern void *D_00303550;
extern u8 *D_01B00048;
extern u8 D_01B00B40[];
extern u8 *func_002B7B20(MeshData *, OpMdDrawReq *);

extern void func_002DCE38(void *, void *, void *);

void func_01B05A20(P6Iter *visit) {
    float mat[16];
    NodeDrawRequest pkt;
    visitDrawChildren(visit);
    if (visit->done & 1) {
        MeshDraw *draw = (MeshDraw *)visit->cur;
        MeshData *mesh = draw->mesh;

        pkt.flags = 0x1C;
        pkt.x1C = 0;
        pkt.points = (u8 *)mesh + mesh->pointsOffset;
        pkt.drawId = mesh->drawId;
        pkt.x3C = (u8 *)mesh + mesh->offset0C;
        pkt.x0C = 0;
        pkt.packetStart = D_00303550;
        pkt.color = draw->color;
        /* DEBT(CAST): Clear both aligned UV words with the original single sd. */
        *(unsigned long *)&pkt.u = 0;
        pkt.x40 = 0;
        func_002DCE38(mat, D_01B00B40, draw->transform->mA0);

        pkt.matrix = mat;
        pkt.packet = D_01B00048;
        pkt.x44 = 0;
        pkt.lightColors = mat;
        pkt.lightPositions = mat;
        pkt.localMatrix = mat;
        D_01B00048 = func_002B7B20(mesh, nodeRequest(&pkt));
    }
}
