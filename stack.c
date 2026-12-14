#include "DS.h"

/* Stack-ийн оройд элемент нэмэх */
void s_push(Stack *p, int x)
{
    Elm *new_elm = malloc(sizeof(Elm));

    if (new_elm == NULL)
        return;

    new_elm->x = x;
    new_elm->next = p->top;

    p->top = new_elm;
    p->len++;
}

/* Stack-ийн оройн элементийг устгах */
void s_pop(Stack *p)
{
    if (p->top == NULL)
        return;

    Elm *temp = p->top;

    p->top = p->top->next;

    free(temp);
    p->len--;
}

/* Stack-ийн элементүүдийг хэвлэх */
void s_print(Stack *p)
{
    Elm *current = p->top;

    while (current != NULL) {
        printf("%d\n", current->x);
        current = current->next;
    }
}