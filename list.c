#include "DS.h"

/* p-ийн зааж буй List-д x утгыг төгсгөлд хийнэ */
void l_push_back(List *p, int x)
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

/* p-ийн зааж буй List-д x утгыг эхэнд хийнэ
   Бүх элементүүд нэг нэг байрлал хойшилно.
 */
void l_push_front(List *p, int x)
{
	Elm *e = (Elm *) malloc(sizeof(Elm));
	e->x = x;
	e->next = p->head;
	p->head = e;
	if (p->tail == NULL)
		p->tail = e;
	p->len++;
}

/*
  p-ийн зааж буй List-д x утгыг pos байрлалд хийнэ
  pos болон түүнээс хойшхи элементүүд нэг байрлал ухарна.
  Тухайн байрлал List-ийн сүүлийн индексээс их бол төгсгөлд орно.
 */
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
	Elm *prev = p->head;
	int i;
	for (i = 0; i < pos - 1; i++)
		prev = prev->next;
	Elm *e = (Elm *) malloc(sizeof(Elm));
	e->x = x;
	e->next = prev->next;
	prev->next = e;
	p->len++;
}


/*
  p-ийн зааж буй List-н эхлэлээс гаргана.
  List-ийн бүх элементүүд нэг нэг байрлал урагшилна
 */
void l_pop_front(List *p)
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

/* p-ийн зааж буй List-н төгсгөлөөс гаргана */
void l_pop_back(List *p)
{
	if (p->head == NULL)
		return;
	if (p->head == p->tail) {
		free(p->head);
		p->head = p->tail = NULL;
	} else {
		Elm *prev = p->head;
		while (prev->next != p->tail)
			prev = prev->next;
		free(p->tail);
		prev->next = NULL;
		p->tail = prev;
	}
	p->len--;
}

/* p-ийн зааж буй List-н pos байрлалаас гаргана.
   pos болон түүнээс хойшхи элементүүд нэг байрлал урагшилна.
   pos байрлалаас гарах боломжгүй бол юу ч хийхгүй.
 */
void l_erase(List *p, int pos)
{
	if (pos < 0 || pos >= p->len)
		return;
	if (pos == 0) {
		l_pop_front(p);
		return;
	}
	Elm *prev = p->head;
	int i;
	for (i = 0; i < pos - 1; i++)
		prev = prev->next;
	Elm *e = prev->next;
	prev->next = e->next;
	if (e == p->tail)
		p->tail = prev;
	free(e);
	p->len--;
}

/*
  p-ийн зааж буй List-н утгуудыг хэвлэнэ.
  Хамгийн эхний элементээс эхлэн дарааллаар, нэг мөрөнд
  нэг л элемент хэвлэнэ.
 */
void l_print(List *p)
{
	Elm *i;
	for (i = p->head; i != NULL; i = i->next)
		printf("%d\n", i->x);
}

/*
  p-ийн зааж буй List-с x тоог хайн олдсон хаягийг буцаана.
  Олдохгүй бол NULL хаяг буцаана.
 */
Elm *l_search(List *p, int x)
{
	Elm *i;
	for (i = p->head; i != NULL; i = i->next)
		if (i->x == x)
			return i;
	return NULL;
}
