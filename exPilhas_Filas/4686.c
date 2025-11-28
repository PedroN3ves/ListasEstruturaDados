#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 50

typedef struct node
{
    int item;
    struct node *next;
} node;

typedef struct queue
{
    node *front;
    node *rear;
} queue;

queue *create_queue()
{
    queue *new_queue = (queue *)malloc(sizeof(queue));
    new_queue->front = NULL;
    new_queue->rear = NULL;
    return new_queue;
}

int isempty(queue *q)
{
    return ((q->front) == NULL && (q->rear) == NULL);
}

void push(queue *q, int item)
{
    node *new_node = (node *)malloc(sizeof(node));
    new_node->item = item;
    new_node->next = NULL;
    if (isempty(q))
    {
        q->front = q->rear = new_node;
        return;
    }
    else
    {
        q->rear->next = new_node;
        q->rear = new_node;
    }
}

void pop(queue *q)
{
    if (isempty(q))
    {
        return;
    }

    node *aux = q->front;
    if (q->front == q->rear)
    {
        q->front = q->rear = NULL;
    }
    else
    {
        q->front = q->front->next;
    }
    free(aux);
}

void sum(queue *q)
{
    if (isempty(q))
    {
        return;
    }

    int summation = 0;
    node *aux = q->front;
    while (aux != NULL)
    {
        summation += aux->item;
        aux = aux->next;
    }
    printf("%d\n", summation);
}

void print_queue(queue *q)
{
    node *aux = q->front;
    while (aux != NULL)
    {
        printf("%d ", aux->item);
        aux = aux->next;
    }
    printf("\n");
}

void inputs()
{
    queue *myQueue = create_queue();
    int item;
    char input[MAX];
    char *function;
    char *item_c;

    while (1)
    {
        fgets(input, MAX, stdin);
        input[strcspn(input, "\n")] = '\0';

        function = strtok(input, " ");
        item_c = strtok(NULL, " ");

        if (strcmp(function, "push") == 0)
        {
            item = atoi(item_c);
            push(myQueue, item);
        }
        else if (strcmp(function, "pop") == 0)
        {
            pop(myQueue);
        }
        else if (strcmp(function, "sum") == 0)
        {
            sum(myQueue);
        }
        else if (strcmp(function, "print") == 0)
        {
            print_queue(myQueue);
        }
        else if (strcmp(function, "exit") == 0)
        {
            return;
        }
    }
}

int main()
{
    inputs();

    return 0;
}