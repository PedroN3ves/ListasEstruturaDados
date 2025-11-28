#include <stdio.h>
#include <stdlib.h>

typedef struct Item
{
    int id;
    int idade;
} Item;

typedef struct node
{
    Item *item;
    struct node *next;
} node;

typedef struct queue
{
    node *head;
    node *tail;
    int contador;
    int n;
} queue;

queue *create_priority_queue(int n)
{
    queue *new_q = (queue *)malloc(sizeof(queue));
    new_q->head = NULL;
    new_q->tail = NULL;
    new_q->contador = 0;
    new_q->n = n;
    return new_q;
}

int isempty(queue *q)
{
    return (q->head == NULL);
}

void enqueue(queue *q, Item *i)
{
    node *new_node = (node *)malloc(sizeof(node));
    new_node->item = i;
    new_node->next = NULL;

    if (isempty(q))
    {
        q->head = q->tail = new_node;
    }
    else
    {
        q->tail->next = new_node;
        q->tail = new_node;
    }
}

void dequeue(queue *idosos, queue *nao_idosos)
{
    if (!isempty(idosos) && idosos->contador < idosos->n)
    {
        node *temp = idosos->head;
        idosos->head = idosos->head->next;
        if (idosos->head == NULL)
        {
            idosos->tail = NULL;
        }
        free(temp->item);
        free(temp);
        idosos->contador++;
    }
    else if (!isempty(nao_idosos))
    {
        node *temp = nao_idosos->head;
        nao_idosos->head = nao_idosos->head->next;
        if (nao_idosos->head == NULL)
        {
            nao_idosos->tail = NULL;
        }
        free(temp->item);
        free(temp);
        idosos->contador = 0;
    }
    else if (!isempty(idosos))
    {
        node *temp = idosos->head;
        idosos->head = idosos->head->next;
        if (idosos->head == NULL)
        {
            idosos->tail = NULL;
        }
        free(temp->item);
        free(temp);
        idosos->contador = 0;
    }
}

void print_queue(queue *q, int is_idoso)
{
    node *aux = q->head;
    if (is_idoso)
    {
        printf("fila de idosos:\n");
    }
    else
    {
        printf("fila de nao-idosos:\n");
    }

    if (aux == NULL)
    {
        printf("fila vazia!\n");
    }
    else
    {
        while (aux != NULL)
        {
            printf("ID: %d IDADE: %d\n", aux->item->id, aux->item->idade);
            aux = aux->next;
        }
    }
}

void inputs()
{
    int n;
    scanf("%d", &n);

    queue *idosos = create_priority_queue(n);
    queue *nao_idosos = create_priority_queue(n);

    char comando;
    while (1)
    {
        scanf(" %c", &comando);

        if (comando == 'f')
        {
            break;
        }

        switch (comando)
        {
        case 'a':
        {
            Item *novo_item = (Item *)malloc(sizeof(Item));
            scanf("%d %d", &novo_item->id, &novo_item->idade);

            if (novo_item->idade > 60)
            {
                enqueue(idosos, novo_item);
            }
            else
            {
                enqueue(nao_idosos, novo_item);
            }
            break;
        }

        case 'r':
        {
            dequeue(idosos, nao_idosos);
            break;
        }

        case 'i':
        {
            print_queue(idosos, 1);
            print_queue(nao_idosos, 0);
            printf("----------\n");
            printf("\n");
            break;
        }
        }
    }
}

int main()
{
    inputs();

    return 0;
}