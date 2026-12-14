#ifndef FFX_GUIDE_ACTOR_H
#define FFX_GUIDE_ACTOR_H

typedef struct GuideMapActorInfo {
    int id;
    int flags;
    float x, y, z;
    float dir;
} GuideMapActorInfo;

void AtelGetActorStartPos(int id, float *x, float *y, float *z);
void AtelGetActorEndPos(int id, float *x, float *y, float *z);
float func_001496F0(int mapIndex);
int AtelGetGuideMapActorInfo(int idx, GuideMapActorInfo *out);
int func_001499A8(int idx, GuideMapActorInfo *out);

#endif
