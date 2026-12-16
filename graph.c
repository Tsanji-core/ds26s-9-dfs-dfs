#include "DS.h"

/*
  Графыг эхлүүлэх функц.
*/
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

/*
  Гүний хайлтаар холбоост бүрдлүүдийг олох функц.
  Стек ашигласан (рекурсгүй) DFS.
*/
void gr_connected_components(Graph *g, int *cc)
{
    cc[0] = 0;

    int n = g->n;
    char *visited = (char *) calloc(n + 1, sizeof(char));
    int *stack = (int *) malloc(sizeof(int) * (n + 1));
    int s, u, top, size;
    Elm *i;

    for (s = 1; s <= n; s++) {
        if (visited[s])
            continue;

        top = 0;
        size = 0;
        stack[top++] = s;
        visited[s] = 1;

        while (top > 0) {
            u = stack[--top];
            size++;
            for (i = g->adj[u].head; i != NULL; i = i->next) {
                if (!visited[i->x]) {
                    visited[i->x] = 1;   /* стекэнд оруулахдаа тэмдэглэнэ */
                    stack[top++] = i->x;
                }
            }
        }
        cc[++cc[0]] = size;
    }

    free(visited);
    free(stack);
}

/*
  Чиглэлгүй графт ирмэг нэмэх функц.
*/
void gr_add_edge(Graph *g, int x, int y)
{
    l_push_back(&g->adj[x], y);
    l_push_back(&g->adj[y], x);
    g->m++;
}
