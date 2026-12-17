/* One function shared by containers 09286, 09411: the includer defines SHARED_FN and declares the types and externs. */
void *SHARED_FN(OvlPoolPart *buf, int count)
{
    int i;
    P8Task *task;

    g_part_buf = buf;
    for (i = 0; i < count; i++, buf++) {
        buf->active = 0;
    }
    g_part_cur = 0;
    g_part_max = count;
    g_part_unk = 0;
    task = fn_ovl_3850(fn_ovl_5718);
    fn_ovl_3a18(task);
    return task;
}
