/* tu_121 0x171530-0x171ce8: low; sa_task (config/tu_map.tsv) */
#include "common.h"
#include "ffx/atel_movie.h"
#include "ffx/tex_anim.h"
#include "ffx/yi_map.h"
#include "ffx/chr_menu_ext.h"
#include "ffx/assert_funcs.h"
#include "ffx/movie_work.h"

INCLUDE_HASM("game/sa/sa_task", func_00171530);

INCLUDE_HASM("game/sa/sa_task", func_00171568);

extern int func_002EF240(char *format, ...);

void func_001715C0(char *message);
INCLUDE_HASM("game/sa/sa_task", func_001715C0);


/* Compact four 32-bit movie pixels to twelve RGB bytes in place. */
void func_001715D8(const volatile u64 *src, u32 count);
INCLUDE_HASM("game/sa/sa_task", func_001715D8);

void func_00171648(s32 on)
{
    int i;

    for (i = 7; i >= 0; i--) {
        D_00597E38[i].group = 0;
    }
}

SaTask *func_00171680(int n, SaTaskEntry entry, int arg, int priority)
{
    SaTask *ret;
    s32 savedScheduler = D_0057CB98;
    SaTaskGroup *ctx = D_00597E38[n].group;
    s32 savedCapacity = D_0057CBA0;

    D_0057CBA4 = ctx->tasks.address;
    D_0057CB98 = ctx->scheduler.address;
    D_0057CBA8 = ctx->queues.address;
    D_0057CBA0 = ctx->capacity;
    ret = func_00171004(entry, arg, priority);
    D_0057CB98 = savedScheduler;
    D_0057CBA0 = savedCapacity;
    return ret;
}

SaTask *func_00171718(SaTaskEntry entry, int arg, int priority)
{
    return func_00171680(0, entry, arg, priority);
}

SaTask *func_00171748(SaTaskEntry entry, int arg, int priority)
{
    return func_00171680(1, entry, arg, priority);
}

SaTask *func_00171778(SaTaskEntry entry, int arg, int priority)
{
    return func_00171680(2, entry, arg, priority);
}

SaTask *func_001717A8(SaTaskEntry entry, int arg, int priority)
{
    return func_00171680(3, entry, arg, priority);
}

SaTask *func_001717D8(SaTaskEntry entry, int arg, int priority)
{
    return func_00171680(4, entry, arg, priority);
}

SaTask *func_00171808(SaTaskEntry entry, int arg, int priority)
{
    return func_00171680(5, entry, arg, priority);
}

SaTask *func_00171838(SaTaskEntry entry, int arg, int priority)
{
    return func_00171680(6, entry, arg, priority);
}

SaTask *func_00171868(SaTaskEntry entry, int arg, int priority)
{
    return func_00171680(7, entry, arg, priority);
}

void func_00171898(int n)
{
    s32 savedScheduler = D_0057CB98;
    SaTaskGroup *ctx = D_00597E38[n].group;
    s32 savedCapacity = D_0057CBA0;

    D_0057CB9C = D_00597E38[n].address;
    D_0057CBA4 = ctx->tasks.address;
    D_0057CB98 = ctx->scheduler.address;
    D_0057CBA8 = ctx->queues.address;
    D_0057CBA0 = ctx->capacity;
    ctx->count++;
    func_001710D4();
    D_0057CB98 = savedScheduler;
    D_0057CBA0 = savedCapacity;
}

void func_00171938(void)
{
    func_00171898(0);
}

void func_00171940(void)
{
    func_00171898(1);
}

void func_00171948(void)
{
    func_00171898(2);
}

void func_00171950(void)
{
    func_00171898(3);
}

void func_00171958(void)
{
    func_00171898(4);
}

void func_00171960(void)
{
    func_00171898(5);
}

void func_00171968(void)
{
    func_00171898(6);
}

void func_00171970(void)
{
    func_00171898(7);
}

/* DEBT(CAST): the allocator's interface accepts an integer address. */
void func_00171978(int n)
{
    SaGroupRef *slot = &D_00597E38[n];
    SaTaskGroup *task = slot->group;

    if (task->owned != 0) {
        func_0011D590(task, 0xA);
    }
    slot->group = 0;
}

void func_001719C0(void)
{
    func_00171978(0);
}

void func_001719C8(void)
{
    func_00171978(1);
}

void func_001719D0(void)
{
    func_00171978(2);
}

void func_001719D8(void)
{
    func_00171978(3);
}

void func_001719E0(void)
{
    func_00171978(4);
}

void func_001719E8(void)
{
    func_00171978(5);
}

void func_001719F0(void)
{
    func_00171978(6);
}

void func_001719F8(void)
{
    func_00171978(7);
}

SaTask *func_00171A00(SaTaskGroup *ctx, SaTaskEntry entry, int arg, int priority)
{
    SaTask *ret;
    s32 savedScheduler = D_0057CB98;
    s32 savedCapacity = D_0057CBA0;

    D_0057CBA4 = ctx->tasks.address;
    D_0057CB98 = ctx->scheduler.address;
    D_0057CBA8 = ctx->queues.address;
    D_0057CBA0 = ctx->capacity;
    ret = func_00171004(entry, arg, priority);
    D_0057CB98 = savedScheduler;
    D_0057CBA0 = savedCapacity;
    return ret;
}

SaTask *func_00171A88(SaTaskEntry entry, int arg, int priority)
{
    return func_00171004(entry, arg, priority);
}

int sa_task_buff_size_get(int n)
{
    /* One 0x20-byte queue link per task, plus the fixed scheduler area and alignment slack. */
    return (n * sizeof(SaTask) + (n << 5) + 0x607) & 0xFFFFFFC0;
}

extern char D_0056C178[]; /* "i!=TASK_GRUPE_MAX" */
extern SaStartSlot D_0030E8C8[8]; /* group call functions */
extern SaHookSlot D_0030E8E8[8]; /* group enter functions */
extern SaHookSlot D_0030E908[8]; /* group leave functions */
void func_00170FBC(void);

SaTaskGroup *sa_task_init2(int n, SaTaskGroup *grp, int owned)
{
    int taskBytes = n * sizeof(SaTask);
    s32 savedScheduler = D_0057CB98;
    s32 savedCapacity = D_0057CBA0;
    s32 taskBase;
    u32 align;
    int i;

    taskBase = (s32)grp + sizeof(*grp);
    align = taskBase & 0xF;
    if (align != 0) {
        align -= 0x10;
        taskBase -= align;
    }
    grp->tasks.ptr = (SaTask *)taskBase;
    for (i = 0; i < 8; i++) {
        if (D_00597E38[i].group == 0) {
            break;
        }
    }
    if (i == 8) {
        func_001577A8(D_0056C178, D_0056C190, 0xFE);
    }
    D_00597E38[i].group = grp;
    grp->group = i;
    grp->tasks.ptr = (SaTask *)taskBase; /* DEBT(ORDER): repeat the base store after publishing the group. */
    D_0057CBA4 = taskBase;
    grp->scheduler.ptr = (SaScheduler *)(taskBase + taskBytes);
    D_0057CB98 = grp->scheduler.address;
    grp->queues.ptr = (SaTaskLink *)(grp->scheduler.ptr + 1);
    D_0057CBA8 = grp->queues.address;
    grp->capacity = n;
    D_0057CBA0 = n;
    grp->call.start = D_0030E8C8[i].start;
    grp->enter.fn = D_0030E8E8[i].fn;
    grp->leave.fn = D_0030E908[i].fn;
    grp->owned = owned;
    grp->count = 0;
    func_00170FBC();
    D_0057CB98 = savedScheduler;
    D_0057CBA0 = savedCapacity;
    return grp;
}

SaTaskGroup *sa_task_init(int n)
{
    return sa_task_init2(n, user_malloc(sa_task_buff_size_get(n), 10, D_0056C190, 0x11A), 1);
}
