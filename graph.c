#include "DS.h"

/*
  Графыг эхлүүлэх
*/
void gr_init_graph(Graph *g, int n)
{
    int i;

    g->adj = (List *)malloc(sizeof(List) * (n + 1));
    g->n = n;
    g->m = 0;

    if (g->adj == NULL)
        return;

    for (i = 0; i <= n; i++) {
        g->adj[i].head = NULL;
        g->adj[i].tail = NULL;
        g->adj[i].len = 0;
    }
}

/*
  Хөрш оройг өсөх дарааллаар жагсаалтад нэмэх
*/
static void add_sorted(List *list, int x)
{
    Elm *node = malloc(sizeof(Elm));

    if (node == NULL)
        return;

    node->x = x;
    node->next = NULL;

    if (list->head == NULL) {
        list->head = list->tail = node;
    }
    else if (x < list->head->x) {
        node->next = list->head;
        list->head = node;
    }
    else {
        Elm *p = list->head;

        while (p->next != NULL && p->next->x <= x)
            p = p->next;

        node->next = p->next;
        p->next = node;

        if (node->next == NULL)
            list->tail = node;
    }

    list->len++;
}

/*
  Түвшний нэвтрэлт (BFS)
*/
void gr_bfs(Graph *g, int s, int pi[])
{
    for (int i = 0; i <= g->n; i++)
        pi[i] = -1;

    if (s < 1 || s > g->n)
        return;

    Queue q;
    q.head = NULL;
    q.tail = NULL;
    q.len = 0;

    pi[s] = -2;

    q_push(&q, s);

    while (q.head != NULL) {
        int u = q.head->x;
        q_pop(&q);

        Elm *p;

        for (p = g->adj[u].head; p != NULL; p = p->next) {
            int v = p->x;

            if (pi[v] == -1) {
                pi[v] = u;
                q_push(&q, v);
            }
        }
    }

    pi[s] = -1;
}

/*
  Замын оройнуудыг хэвлэх
*/
void gr_print_path(int pi[], int s, int t)
{
    Stack st;
    st.len = 0;
    st.top = NULL;

    if (s == t) {
        printf("1\n%d\n", s);
        return;
    }

    if (pi[t] == -1) {
        printf("-1\n");
        return;
    }

    int current = t;

    while (current != s && current != -1) {
        s_push(&st, current);
        current = pi[current];
    }

    if (current != s) {
        printf("-1\n");

        while (st.top != NULL)
            s_pop(&st);

        return;
    }

    s_push(&st, s);

    printf("%d\n", st.len);

    while (st.top != NULL) {
        printf("%d", st.top->x);
        s_pop(&st);

        if (st.top != NULL)
            printf(" ");
    }

    printf("\n");
}

/*
  Чиглэлгүй графт ирмэг нэмэх
*/
void gr_add_edge(Graph *g, int x, int y)
{
    if (x < 1 || x > g->n || y < 1 || y > g->n)
        return;

    add_sorted(&g->adj[x], y);
    add_sorted(&g->adj[y], x);

    g->m++;
}