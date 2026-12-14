
#include "DS.h"

/* DFS туслах функц */
static int dfs(Graph *g, int v, int *cc, int component)
{
    cc[v] = component;
    int size = 1;

    Elm *cur = g->adj[v].head;

    while (cur != NULL) {
        int u = cur->x;

        if (cc[u] == 0) {
            size += dfs(g, u, cc, component);
        }

        cur = cur->next;
    }

    return size;
}

/* Графыг эхлүүлэх */
void gr_init_graph(Graph *g, int n)
{
    int i;

    g->adj = (List *) malloc(sizeof(List) * (n + 1));
    g->n = n;
    g->m = 0;

    for (i = 0; i <= n; i++) {
        g->adj[i].head = g->adj[i].tail = NULL;
        g->adj[i].len = 0;
    }
}

/* Холбоост бүрдлүүдийг олох */
void gr_connected_components(Graph *g, int *cc)
{
    cc[0] = 0;

    for (int i = 1; i <= g->n; i++) {
        cc[i] = 0;
    }

    for (int i = 1; i <= g->n; i++) {
        if (cc[i] == 0) {
            cc[0]++;
            cc[cc[0]] = dfs(g, i, cc, cc[0]);
        }
    }
}

/* Чиглэлгүй графт ирмэг нэмэх */
void gr_add_edge(Graph *g, int x, int y)
{
    l_push_back(&g->adj[x], y);
    l_push_back(&g->adj[y], x);

    g->m++;
}
