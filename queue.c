#include "DS.h"

/* p-ийн зааж буй Queue-д x утгыг хийнэ */
void q_push(Queue *p, int x)
{
        Elm *e = (Elm *) malloc(sizeof(Elm));
        e->x = x;
        e->next = NULL;
        if (p->tail == NULL)
                p->head = p->tail = e;
        else {
                p->tail->next = e;
                p->tail = e;
        }
        p->len++;
}

/* p-ийн зааж буй Queue-с гаргана */
void q_pop(Queue *p)
{
        if (p->head == NULL)
                return;
        Elm *e = p->head;
        p->head = e->next;
        if (p->head == NULL)
                p->tail = NULL;
        free(e);
        p->len--;
}

/*
  p-ийн зааж буй Queue-н утгуудыг хэвлэнэ.
  Хамгийн эхний элементээс эхлэн дарааллаар, нэг мөрөнд
  нэг л элемент хэвлэнэ.
 */
void q_print(Queue *p)
{
        Elm *i;
        for (i = p->head; i != NULL; i = i->next)
                printf("%d\n", i->x);
}
