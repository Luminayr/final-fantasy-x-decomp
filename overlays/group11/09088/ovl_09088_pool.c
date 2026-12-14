#include "scene.h"

extern PoolNode D_01B049F8[1023];
extern u16 D_01B079EC;
extern u16 D_01B079EE;

PoolNode *func_01B029D0(void);
void func_01B02A60(PoolNode *node);
PoolNode *func_01B02A78(ParticleList *list, void *val);

void func_01B025D0(void)
{
    int i;
    PoolNode *p = D_01B049F8;

    for (i = 0; i < 1023; i++, p++) {
        p->val = 0;
    }
    D_01B079EE = 0;
    D_01B079EC = 1023;
}

int func_01B02618(void)
{
    return D_01B079EC;
}

void func_01B02628(ParticleList *list)
{
    list->links.val = 0;
    list->links.next = 0;
    list->links.prev = 0;
    list->count = 0;
}

int func_01B02640(ParticleList *list, void *val)
{
    PoolNode *node = func_01B029D0();

    if (node == 0) {
        return 0;
    }
    if (list->links.prev == 0) {
        node->next = 0;
        node->prev = 0;
        list->links.next = node;
        list->links.prev = node;
    } else {
        node->prev = 0;
        node->next = list->links.prev;
        list->links.prev->prev = node;
        list->links.prev = node;
    }
    node->val = (PoolNode *)val;
    list->count++;
    return 1;
}

int func_01B026C0(ParticleList *list, void *val)
{
    PoolNode *node = func_01B029D0();

    if (node == 0) {
        return 0;
    }
    if (list->links.next == 0) {
        node->next = 0;
        node->prev = 0;
        list->links.next = node;
        list->links.prev = node;
    } else {
        node->prev = list->links.next;
        node->next = 0;
        list->links.next->next = node;
        list->links.next = node;
    }
    node->val = (PoolNode *)val;
    list->count++;
    return 1;
}

int func_01B02740(ParticleList *list)
{
    PoolNode *node = list->links.prev;

    if (node == 0) {
        return 0;
    }
    list->links.prev = node->next;
    if (list->links.prev == 0) {
        list->links.next = 0;
    } else {
        list->links.prev->prev = 0;
    }
    if (list->links.val == node) {
        list->links.val = node->next;
    }
    func_01B02A60(node);
    list->count--;
    return 1;
}

int func_01B027B0(ParticleList *list)
{
    PoolNode *node = list->links.next;

    if (node == 0) {
        return 0;
    }
    list->links.next = node->prev;
    if (list->links.next == 0) {
        list->links.prev = 0;
    } else {
        list->links.next->next = 0;
    }
    if (list->links.val == node) {
        list->links.val = node->next;
    }
    func_01B02A60(node);
    list->count--;
    return 1;
}

int func_01B02820(ParticleList *list, void *val)
{
    PoolNode *node = func_01B02A78(list, val);

    if (node == 0) {
        return 0;
    }
    if (node == list->links.prev) {
        return func_01B02740(list);
    }
    if (node == list->links.next) {
        return func_01B027B0(list);
    }
    if (list->links.val == node) {
        list->links.val = node->next;
    }
    node->prev->next = node->next;
    node->next->prev = node->prev;
    func_01B02A60(node);
    list->count--;
    return 1;
}

void func_01B028C0(ParticleList *list)
{
    PoolNode *node = list->links.prev;
    PoolNode *next;

    if (node == 0) {
        return;
    }
    for (next = node->next; next != 0; node = next, next = next->next) {
        func_01B02A60(node);
    }
    func_01B02628(list);
}

void func_01B02930(ParticleList *list)
{
    if (list->links.val != 0) {
        list->links.val = list->links.val->prev;
    }
}

void func_01B02950(ParticleList *list)
{
    if (list->links.val != 0) {
        list->links.val = list->links.val->next;
    }
}

void *func_01B02970(ParticleList *list)
{
    PoolNode *node = list->links.prev;

    if (node == 0) {
        return 0;
    }
    return node->val;
}

void *func_01B02990(ParticleList *list)
{
    if (list->links.next == 0) {
        return 0;
    }
    return list->links.next->val;
}

void *func_01B029B0(ParticleList *list)
{
    if (list->links.val == 0) {
        return 0;
    }
    return list->links.val->val;
}

PoolNode *func_01B029D0(void)
{
    int idx;
    PoolNode *node;

    if (D_01B079EC == 0) {
        return 0;
    }
    idx = D_01B079EE;
    while ((node = &D_01B049F8[idx])->val != 0) {
        idx = (idx + 2) % 1023;
    }
    D_01B079EC--;
    return node;
}

void func_01B02A60(PoolNode *node)
{
    node->val = 0;
    D_01B079EC++;
}

PoolNode *func_01B02A78(ParticleList *list, void *val)
{
    PoolNode *node = list->links.prev;

    while (node != 0) {
        if (node->val == (PoolNode *)val) {
            return node;
        }
        node = node->next;
    }
    return 0;
}
