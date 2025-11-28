#include <stdio.h>
#include <stdlib.h>
#define ITEM char
#define TAM 50

typedef struct deque
{
    ITEM vet[TAM];
    int front, rear;
} TDeque;

void create(TDeque *d)
{
    d->front = -1;
    d->rear = -1;
}

void destroy(TDeque *d)
{
    d->front = d->rear;
}

int isfull(TDeque *d)
{
    return ((d->rear + 1) % TAM == d->front);
}

int isempty(TDeque *d)
{
    return (d->front == -1 && d->rear == -1);
}

void store(TDeque *d, int extremidade, ITEM x)
{
    if (extremidade == 1)
    {
        if (isfull(d))
        {
            return;
        }
        if (isempty(d))
        {
            d->front = 0;
            d->rear = 0;
        }
        else
        {
            d->front = (d->front - 1 + TAM) % TAM;
        }
        d->vet[d->front] = x;
    }
    else if (extremidade == 2)
    {
        if (isfull(d))
        {
            return;
        }
        if (isempty(d))
        {
            d->front = 0;
            d->rear = 0;
        }
        else
        {
            d->rear = (d->rear + 1) % TAM;
        }
        d->vet[d->rear] = x;
    }
}

ITEM retrieve(TDeque *d, int extremidade)
{
    if (extremidade == 1)
    {
        if (isempty(d))
        {
            abort();
        }
        ITEM temp = d->vet[d->front];
        d->front = (d->front + 1) % TAM;
        return temp;
    }
    else if (extremidade == 2)
    {
        if (isempty(d))
        {
            abort();
        }
        ITEM temp = d->vet[d->rear];
        d->rear = (d->rear - 1 + TAM) % TAM;
        return temp;
    }
}

void preenche(TDeque *d)
{
    ITEM x;
    int qtd, extremidade, i;

    scanf("%d%*c", &qtd);

    for (i = 0; i < qtd; i++)
    {
        scanf("%c %d%*c", &x, &extremidade);
        store(d, extremidade, x);
    }
}

void exibe(TDeque *d)
{
    int extremidade;

    while (scanf("%d", &extremidade) != EOF)
    {
        if (extremidade == 1)
            printf("INICIO = %c\n", retrieve(d, extremidade));
        else
            printf("FIM = %c\n", retrieve(d, extremidade));
    }
}

int main(void)
{
    TDeque d;

    create(&d);
    preenche(&d);
    exibe(&d);
    destroy(&d);

    return 0;
}