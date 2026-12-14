#include "p8_overlay.h"

extern P8Node D_01B07B28[1023];
extern u16 D_01B0AB1C;
extern u16 D_01B0AB1E;

P8Node *func_01B04AF8(void);
void func_01B04BA8(P8Node *node);
P8Node *func_01B04BC0(P8List *list, void *val);

void func_01B046F8(void)
{
    int i;
    P8Node *p = D_01B07B28;

    for (i = 0; i < 1023; i++, p++) {
        p->val = 0;
    }
    D_01B0AB1E = 0;
    D_01B0AB1C = 1023;
}

int func_01B04740(void)
{
    return D_01B0AB1C;
}

void func_01B04750(P8List *list)
{
    list->links.iter.cur = 0;
    list->links.node.next = 0;
    list->links.node.prev = 0;
    list->count = 0;
}

int func_01B04768(P8List *list, void *val)
{
    P8Node *node = func_01B04AF8();

    if (node == 0) {
        return 0;
    }
    if (list->links.node.prev == 0) {
        node->next = 0;
        node->prev = 0;
        list->links.node.next = node;
        list->links.node.prev = node;
    } else {
        node->prev = 0;
        node->next = list->links.node.prev;
        list->links.node.prev->prev = node;
        list->links.node.prev = node;
    }
    node->val = val;
    list->count++;
    return 1;
}

int func_01B047E8(P8List *list, void *val)
{
    P8Node *node = func_01B04AF8();

    if (node == 0) {
        return 0;
    }
    if (list->links.node.next == 0) {
        node->next = 0;
        node->prev = 0;
        list->links.node.next = node;
        list->links.node.prev = node;
    } else {
        node->prev = list->links.node.next;
        node->next = 0;
        list->links.node.next->next = node;
        list->links.node.next = node;
    }
    node->val = val;
    list->count++;
    return 1;
}

int func_01B04868(P8List *list)
{
    P8Node *node = list->links.node.prev;

    if (node == 0) {
        return 0;
    }
    list->links.node.prev = node->next;
    if (list->links.node.prev == 0) {
        list->links.node.next = 0;
    } else {
        list->links.node.prev->prev = 0;
    }
    if (list->links.iter.cur == node) {
        list->links.iter.cur = node->next;
    }
    func_01B04BA8(node);
    list->count--;
    return 1;
}

int func_01B048D8(P8List *list)
{
    P8Node *node = list->links.node.next;

    if (node == 0) {
        return 0;
    }
    list->links.node.next = node->prev;
    if (list->links.node.next == 0) {
        list->links.node.prev = 0;
    } else {
        list->links.node.next->next = 0;
    }
    if (list->links.iter.cur == node) {
        list->links.iter.cur = node->next;
    }
    func_01B04BA8(node);
    list->count--;
    return 1;
}

int func_01B04948(P8List *list, void *val)
{
    P8Node *node = func_01B04BC0(list, val);

    if (node == 0) {
        return 0;
    }
    if (node == list->links.node.prev) {
        return func_01B04868(list);
    }
    if (node == list->links.node.next) {
        return func_01B048D8(list);
    }
    if (list->links.iter.cur == node) {
        list->links.iter.cur = node->next;
    }
    node->prev->next = node->next;
    node->next->prev = node->prev;
    func_01B04BA8(node);
    list->count--;
    return 1;
}

void func_01B049E8(P8List *list)
{
    P8Node *node = list->links.node.prev;
    P8Node *next;

    if (node == 0) {
        return;
    }
    for (next = node->next; next != 0; node = next, next = next->next) {
        func_01B04BA8(node);
    }
    func_01B04750(list);
}

void func_01B04A58(P8List *list)
{
    if (list->links.iter.cur != 0) {
        list->links.iter.cur = list->links.iter.cur->prev;
    }
}

void func_01B04A78(P8List *list)
{
    if (list->links.iter.cur != 0) {
        list->links.iter.cur = list->links.iter.cur->next;
    }
}

void *func_01B04A98(P8List *list)
{
    P8Node *node = list->links.node.prev;

    if (node == 0) {
        return 0;
    }
    return node->val;
}

void *func_01B04AB8(P8List *list)
{
    if (list->links.node.next == 0) {
        return 0;
    }
    return list->links.node.next->val;
}

void *func_01B04AD8(P8List *list)
{
    if (list->links.iter.cur == 0) {
        return 0;
    }
    return list->links.iter.cur->val;
}

P8Node *func_01B04AF8(void)
{
    int idx;
    P8Node *node;

    if (D_01B0AB1C == 0) {
        return 0;
    }
    idx = D_01B0AB1E;
    while ((node = &D_01B07B28[idx])->val != 0) {
        idx = (idx + 2) % 1023;
    }
    D_01B0AB1E = (D_01B0AB1E + 1) % 1023;
    D_01B0AB1C--;
    return node;
}

void func_01B04BA8(P8Node *node)
{
    node->val = 0;
    D_01B0AB1C++;
}

P8Node *func_01B04BC0(P8List *list, void *val)
{
    P8Node *node = list->links.node.prev;

    while (node != 0) {
        if (node->val == val) {
            return node;
        }
        node = node->next;
    }
    return 0;
}
