#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 1000

typedef struct node
{
    char *item;
    int priority;
    struct node *next;
} node;

typedef struct priority_queue
{
    node *head;
} priority_queue;

priority_queue *create_priority_queue()
{
    priority_queue *new_pq = (priority_queue *)malloc(sizeof(priority_queue));
    new_pq->head = NULL;
    return new_pq;
}

int isempty(priority_queue *pq)
{
    return (pq->head == NULL);
}

void enqueue(priority_queue *pq, char *item, int priority)
{
    node *new_node = (node *)malloc(sizeof(node));
    new_node->item = strdup(item);
    new_node->priority = priority;
    if (isempty(pq) || priority <= pq->head->priority)
    {
        new_node->next = pq->head;
        pq->head = new_node;
    }
    else
    {
        node *current = pq->head;
        while (current->next != NULL && priority > current->next->priority)
        {
            current = current->next;
        }
        new_node->next = current->next;
        current->next = new_node;
    }
}

void print_priority_queue(priority_queue *pq)
{
    if (isempty(pq))
    {
        printf("\n");
        return;
    }
    node *aux = pq->head;
    while (aux != NULL)
    {
        printf("%d. %s\n", aux->priority, aux->item);
        aux = aux->next;
    }
    printf("\n");
}

int main()
{
    priority_queue *pq = create_priority_queue();
    int menu, priority;
    char item[MAX];

    while (1)
    {
        scanf("%d", &menu);
        getchar();

        if (menu == 0)
        {
            break;
        }
        else if (menu == 1)
        {
            fgets(item, MAX, stdin);
            item[strcspn(item, "\n")] = '\0';

            scanf("%d", &priority);
            getchar();

            enqueue(pq, item, priority);
        }
        else if (menu == 2)
        {
            print_priority_queue(pq);
        }
    }

    return 0;
}