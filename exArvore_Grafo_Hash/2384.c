#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define MAX 10000

typedef struct adj_list
{
    int item;
    struct adj_list *next;
} adj_list;

typedef struct graph
{
    adj_list *vertices[MAX];
    short visited[MAX];
} graph;

typedef struct queue
{
    int items[MAX];
    int front;
    int rear;
} queue;

graph *create_graph(int V)
{
    graph *new_graph = (graph *)malloc(sizeof(graph));
    for (int i = 0; i < V; i++)
    {
        new_graph->vertices[i] = NULL;
        new_graph->visited[i] = 0;
    }
    return new_graph;
}

adj_list *create_adj_list(int item)
{
    adj_list *new_adj_list = (adj_list *)malloc(sizeof(adj_list));
    new_adj_list->item = item;
    new_adj_list->next = NULL;
    return new_adj_list;
}

void add_edge(graph *Graph, int vertex1, int vertex2)
{
    adj_list *vertex = create_adj_list(vertex2);
    vertex->next = Graph->vertices[vertex1];
    Graph->vertices[vertex1] = vertex;

    vertex = create_adj_list(vertex1);
    vertex->next = Graph->vertices[vertex2];
    Graph->vertices[vertex2] = vertex;
}

queue *create_queue()
{
    queue *q = (queue *)malloc(sizeof(queue));
    q->front = -1;
    q->rear = -1;
    return q;
}

int is_empty(queue *q)
{
    return q->rear == -1;
}

void enqueue(queue *q, int value)
{
    if (q->rear == MAX - 1)
        return;
    if (q->front == -1)
        q->front = 0;
    q->rear++;
    q->items[q->rear] = value;
}

int dequeue(queue *q)
{
    int item;
    if (is_empty(q))
    {
        item = -1;
    }
    else
    {
        item = q->items[q->front];
        q->front++;
        if (q->front > q->rear)
        {
            q->front = q->rear = -1;
        }
    }
    return item;
}

bool my_bfs(graph *Graph, int source, int destination)
{
    queue *q = create_queue();
    Graph->visited[source] = 1;
    enqueue(q, source);

    while (!is_empty(q))
    {
        int current = dequeue(q);

        if (current == destination)
        {
            return true;
        }

        adj_list *adj = Graph->vertices[current];
        while (adj != NULL)
        {
            int neighbor = adj->item;
            if (!Graph->visited[neighbor])
            {
                Graph->visited[neighbor] = 1;
                enqueue(q, neighbor);
            }
            adj = adj->next;
        }
    }

    return false;
}

int main()
{
    int V, P;
    scanf("%d %d", &V, &P);
    graph *Graph = create_graph(V);

    int V1, V2;
    for (int i = 0; i < P; i++)
    {
        scanf("%d %d", &V1, &V2);
        add_edge(Graph, V1, V2);
    }

    int S, D;
    scanf("%d %d", &S, &D);
    bool exists = my_bfs(Graph, S, D);
    printf(exists ? "EXISTE" : "NAO EXISTE");

    return 0;
}