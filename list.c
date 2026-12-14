
#include "DS.h"

/* Төгсгөлд нэмэх */
void l_push_back(List *p, int x)
{
    Elm *new = malloc(sizeof(Elm));

    new->x = x;
    new->next = NULL;

    if (p->head == NULL) {
        p->head = new;
        p->tail = new;
    }
    else {
        p->tail->next = new;
        p->tail = new;
    }

    p->len++;
}

/* Эхэнд нэмэх */
void l_push_front(List *p, int x)
{
    Elm *new = malloc(sizeof(Elm));

    new->x = x;
    new->next = p->head;

    p->head = new;

    if (p->tail == NULL) {
        p->tail = new;
    }

    p->len++;
}

/* pos байрлалд нэмэх */
void l_insert(List *p, int x, int pos)
{
    if (pos <= 0) {
        l_push_front(p, x);
        return;
    }

    if (pos >= p->len) {
        l_push_back(p, x);
        return;
    }

    Elm *new = malloc(sizeof(Elm));
    new->x = x;

    Elm *cur = p->head;

    for (int i = 0; i < pos - 1; i++) {
        cur = cur->next;
    }

    new->next = cur->next;
    cur->next = new;

    p->len++;
}

/* Эхнээс устгах */
void l_pop_front(List *p)
{
    if (p->head == NULL)
        return;

    Elm *temp = p->head;

    p->head = p->head->next;

    free(temp);

    p->len--;

    if (p->head == NULL) {
        p->tail = NULL;
    }
}

/* Төгсгөлөөс устгах */
void l_pop_back(List *p)
{
    if (p->head == NULL)
        return;

    if (p->head == p->tail) {
        free(p->head);

        p->head = NULL;
        p->tail = NULL;
        p->len = 0;

        return;
    }

    Elm *cur = p->head;

    while (cur->next != p->tail) {
        cur = cur->next;
    }

    free(p->tail);

    p->tail = cur;
    p->tail->next = NULL;

    p->len--;
}

/* pos байрлалаас устгах */
void l_erase(List *p, int pos)
{
    if (pos < 0 || pos >= p->len)
        return;

    if (pos == 0) {
        l_pop_front(p);
        return;
    }

    Elm *cur = p->head;

    for (int i = 0; i < pos - 1; i++) {
        cur = cur->next;
    }

    Elm *temp = cur->next;

    cur->next = temp->next;

    if (temp == p->tail) {
        p->tail = cur;
    }

    free(temp);

    p->len--;
}

/* Хэвлэх */
void l_print(List *p)
{
    Elm *cur = p->head;

    while (cur != NULL) {
        printf("%d\n", cur->x);
        cur = cur->next;
    }
}

/* Хайх */
Elm *l_search(List *p, int x)
{
    Elm *cur = p->head;

    while (cur != NULL) {
        if (cur->x == x) {
            return cur;
        }

        cur = cur->next;
    }

    return NULL;
}
