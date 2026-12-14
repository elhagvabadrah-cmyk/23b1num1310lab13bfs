#include "DS.h"

/* Queue-ийн төгсгөлд элемент нэмэх */
void q_push(Queue *p, int x)
{
    Elm *new_elm = malloc(sizeof(Elm));

    if (new_elm == NULL)
        return;

    new_elm->x = x;
    new_elm->next = NULL;

    if (p->head == NULL) {
        p->head = new_elm;
        p->tail = new_elm;
    } else {
        p->tail->next = new_elm;
        p->tail = new_elm;
    }

    p->len++;
}

/* Queue-ийн эхний элементийг гаргах */
void q_pop(Queue *p)
{
    if (p->head == NULL)
        return;

    Elm *temp = p->head;

    p->head = p->head->next;

    free(temp);
    p->len--;

    if (p->head == NULL)
        p->tail = NULL;
}

/* Queue-ийн бүх элементийг хэвлэх */
void q_print(Queue *p)
{
    Elm *current = p->head;

    while (current != NULL) {
        printf("%d\n", current->x);
        current = current->next;
    }
}