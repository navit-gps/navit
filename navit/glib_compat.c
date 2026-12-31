#include <glib.h>

void g_list_free_full(GList *list, GDestroyNotify free_func) {
    GList *iter = list;
    while (iter) {
        GList *next = iter->next;
        free_func(iter->data);
        iter = next;
    }
    g_list_free(list);
}
