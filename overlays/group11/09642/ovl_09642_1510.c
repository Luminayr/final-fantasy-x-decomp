#include "blur_track.h"
#include "common.h"

typedef struct {
    u8 pad00[0xAE0];
    BlurTrack blur;
    u8 padAFC[0x84];
    u8 fB80[0x10];
} Work1510;

extern Work1510 *D_01B09148;

extern void func_00118098(int, int);
extern void func_01B08218(BlurTrack *, int);
extern void func_01B08368(void *, int, int, float, float);

void func_01B01510(void)
{
    void *cursor = D_01B09148;
    {
        Work1510 *scene = cursor;
        func_01B08368(scene->fB80, 1, 0, 1.0f, 0.5f);
        scene->blur.onFinish = 0;
        cursor = &scene->blur;
    }
    {
        int duration = 0x96;
        BlurTrack *arg = cursor;
        BlurTrack *blur = cursor;
        /* DEBT(ORDER): Load the duration before setting up the blur argument. */
        __asm__("" : "+r"(duration));
        /* DEBT(ORDER): Keep the call argument separate from the store base. */
        __asm__("" : "+r"(arg));
        blur->start = 0x64;
        /* DEBT(ORDER): Write the initial strength before clearing the endpoint. */
        __asm__("" : : "m"(blur->start));
        blur->end = 0;
        blur->delay = 0;
        func_01B08218(arg, duration);
    }
    /* DEBT(ORDER): Keep the blur address live across registration. */
    __asm__("" : : "r"(cursor));
    func_00118098(0, 0x10000);
    func_00118098(1, 0x8000);
}
