/* One function shared by containers 09047, 09125: the includer defines SHARED_FN and declares the types and externs. */
void SHARED_FN(register P6AttachArg *arg)
{
    P6Node *node = arg->node;
    P6Node *parent = arg->parent;

    node->mark = 255;
    node->first = node->last = node;
    node->parent = parent;
    node->b1B = 0;
    if (parent != 0) {
        node->next = parent;
        node->prev = parent->last;
        if (parent->last == parent) {
            parent->first = node;
        } else {
            parent->last->next = node;
        }
        parent->last = node;
        parent->count++;
    }
}
