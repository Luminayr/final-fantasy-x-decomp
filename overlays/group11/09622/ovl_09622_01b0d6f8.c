#include "../../particle_node_init.h"

extern u8 g_vtable_d6f8[];
extern int func_00282478(void *);

void ovl_09622_d6f8(ParticleNodeInit *args)
{
    ParticleNodeInit *ap = args;
    ParticleNode *node = ap->node;
    ParticleNode *parent = ap->parent;
    int r;

    node->vtable = g_vtable_d6f8;
    node->flag1A = 0xFF;
    node->head = node;
    node->tail = node;
    node->parent = parent;
    node->flag1B = 0;

    if (parent != 0) {
        node->prev = parent;
        node->next = parent->head;
        if (parent->head == parent) {
            parent->tail = node;
        } else {
            parent->head->prev = node;
        }
        parent->head = node;
        parent->child_count++;
    }

    {
        void *p40r = ap->p40;
        void *d30 = &node->pathState;
        {
            void *p4Cr = ap->p4C;
            {
                /* DEBT(REG): Keep the offset-0x44 source in v1 across the float constant load. */
                register void *p44r __asm__("$3") = ap->p44;
                /* DEBT(REG): Keep the offset-0x48 source in a1 until it is stored. */
                register void *p48r __asm__("$5") = ap->p48;
                float one = 1.0f;
                /* DEBT(ORDER): Keep the message and both field values live through the constant load. */
                __asm__("" : "+r"(ap), "+r"(p44r), "+r"(p48r), "+f"(one));
                {
                    /* DEBT(REG): Reuse a2 for the pool once the message has been consumed. */
                    register void *p50r __asm__("$6") = ap->pool;
                    node->p4C = p4Cr;
                    /* DEBT(ORDER): Store the offset-0x4C field before the adjacent pointers. */
                    __asm__("" : : "m"(node->p4C));
                    node->p44 = p44r;
                    node->p48 = p48r;
                    node->pool = p50r;
                    node->p40 = p40r;
                    node->f20 = one;
                    node->flag54 = 0;
                    node->f2C = one;
                    node->f28 = one;
                    /* DEBT(ORDER): Store the third component before passing the embedded state. */
                    __asm__("" : : "m"(node->f28));
                    node->f24 = one;
                }
            }
        }
        r = func_00282478(d30);
        /* DEBT(ORDER): Keep the initializer call and its result live through the end of the function. */
        __asm__("" : : "r"(r));
    }
}
