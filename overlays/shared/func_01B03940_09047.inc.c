/* One function shared by containers 09047, 09125: the includer defines SHARED_FN and declares the types and externs. */
void SHARED_FN(register P6AttachArg *arg)
{
    P6Node *node = arg->node;
    P6Node *parent = node->parent;

    if (parent == 0) {
        return;
    }
    parent->count--;
    if (node->next == parent) {
        parent->last = node->prev;
    } else {
        node->next->prev = node->prev;
    }
    if (node->prev == parent) {
        parent->first = node->next;
    } else {
        node->prev->next = node->next;
    }
    node->next = node->prev = node;
    node->parent = 0;
}
