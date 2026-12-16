#include "DS.h"
/*
  Графыг эхлүүлэх функц: `g` графын хөршүүдийг хадгалах жагсаалтан хүснэгтийг эхлүүлэх функц.
  Санах ойг бэлдэж, жагсаалтын `head`, `tail` утгуудад `NULL` онооно.
 */
void gr_init_graph(Graph *g, int n)
{
	int i;
	g->adj = (List *) malloc(sizeof(List) * (n + 1));
	g->n = n;
	for (i = 0; i <= n; i++) {
		g->adj[i].head = g->adj[i].tail = NULL;#include "DS.h"
/*
  Графыг эхлүүлэх функц: `g` графын хөршүүдийг хадгалах жагсаалтан хүснэгтийг эхлүүлэх функц.
  Санах ойг бэлдэж, жагсаалтын `head`, `tail` утгуудад `NULL` онооно.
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

static int cmp_int(const void *a, const void *b)
{
	int x = *(const int *) a, y = *(const int *) b;
	return (x > y) - (x < y);
}

/*
  Төвшний нэвтрэлтийн функц: `g` граф дээр `s` оройгоос эхлэн төвшний нэвтрэлтийг хийнэ.
  `pi`: Төвшний нэвтрэлт хийсний дараа `pi[u]` нь `u` оройд ямар оройгоос ирснийг хадгална.
 */
void gr_bfs(Graph *g, int s, int pi[])
{
	int n = g->n, u, k, j;
	char *visited = (char *) calloc(n + 1, sizeof(char));
	int *nb = (int *) malloc(sizeof(int) * (2 * g->m + 1));
	Queue q;
	Elm *i;

	q.head = q.tail = NULL;
	q.len = 0;

	for (u = 0; u <= n; u++)
		pi[u] = -1;

	visited[s] = 1;
	q_push(&q, s);

	while (q.head != NULL) {
		u = q.head->x;
		q_pop(&q);

		/* Хөршүүдийг өсөх дарааллаар үзэж, хамгийн бага
		   лексикографийн замыг олно. */
		k = 0;
		for (i = g->adj[u].head; i != NULL; i = i->next)
			nb[k++] = i->x;
		qsort(nb, k, sizeof(int), cmp_int);

		for (j = 0; j < k; j++) {
			if (!visited[nb[j]]) {
				visited[nb[j]] = 1;
				pi[nb[j]] = u;
				q_push(&q, nb[j]);
			}
		}
	}

	free(visited);
	free(nb);
}

/*
  Замын оройнуудыг хэвлэх функц: `pi` хүснэгтээс `s`, `t` орой хоорондын замын мэдээллийг хэвлэнэ.
  Хамгийн эхний мөрөнд замын уртыг, дараагийн мөрөнд `s` оройгоос эхлэн ямар оройгоор дамжиж
  очиж байгаа оройнуудыг 1 хоосон зайгаар тусгаарлан хэвлэнэ.
  Хэрэв зам байхгүй бол `-1` гэсэн ганц утга хэвлэнэ.
 */
void gr_print_path(int pi[], int s, int t)
{
	Stack st;
	st.len = 0;
	st.top = NULL;

	if (s != t && pi[t] == -1) {
		printf("-1\n");
		return;
	}

	int v;
	for (v = t; v != -1; v = pi[v])
		s_push(&st, v);          /* t-ээс s хүртэл стекэнд хийнэ */

	printf("%d\n", st.len);
	while (st.top != NULL) {         /* s-ээс t хүртэл гаргана */
		printf("%d", st.top->x);
		s_pop(&st);
		printf("%c", st.top != NULL ? ' ' : '\n');
	}
}

/*
  Ирмэг нэмэх функц: `g` графын ирмэгүүдийг хадгалах `adj` жагсаалтан хүснэгтэд ирмэг нэмнэ.
  Уг граф нь чиглэлгүй граф тул `x`-с `y`, `y`-с `x` гэсэн хоёр ирмэгийг оруулна.
 */
void gr_add_edge(Graph *g, int x, int y)
{
	l_push_back(&g->adj[x], y);
	l_push_back(&g->adj[y], x);
	g->m++;
}
		g->adj[i].len = 0;
	}
}

/*
  Төвшний нэвтрэлтийн функц: `g` граф дээр `s` оройгоос эхлэн төвшний нэвтрэлтийг хийнэ.
  `pi`: Төвшний нэвтрэлт хийсний дараа `pi[u]` нь `u` оройд ямар оройгоос ирснийг хадгална.
 */
void gr_bfs(Graph *g, int s, int pi[])
{
	/* Энд функцийг хэрэгжүүл */
}

/*
  Замын оройнуудыг хэвлэх функц: `pi` хүснэгтээс `s`, `t` орой хоорондын замын мэдээллийг хэвлэнэ.
  Хамгийн эхний мөрөнд замын уртыг, дараагийн мөрөнд `s` оройгоос эхлэн ямар оройгоор дамжиж
  очиж байгаа оройнуудыг 1 хоосон зайгаар тусгаарлан хэвлэнэ.
  Хэрэв зам байхгүй бол `-1` гэсэн ганц утга хэвлэнэ.
 */
void gr_print_path(int pi[], int s, int t)
{
	Stack st;
	st.len = 0;
	st.top = NULL;
	/* Энд функцийг хэрэгжүүл */
	//...
}

/*
  Ирмэг нэмэх функц: `g` графын ирмэгүүдийг хадгалах `adj` жагсаалтан хүснэгтэд ирмэг нэмнэ.
  Уг граф нь чиглэлгүй граф тул `x`-с `y`, `y`-с `x` гэсэн хоёр ирмэгийг оруулна.
 */
void gr_add_edge(Graph *g, int x, int y)
{
	/* Энд функцийг хэрэгжүүл */	
}
