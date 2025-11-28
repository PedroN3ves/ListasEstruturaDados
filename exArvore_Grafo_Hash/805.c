#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
    int distance[MAX];
    int predecessor[MAX];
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
        new_graph->distance[i] = -1;
        new_graph->predecessor[i] = -1;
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
    adj_list *new_edge = create_adj_list(vertex2);
    adj_list *current = Graph->vertices[vertex1];
    adj_list *prev = NULL;

    while (current != NULL && current->item < vertex2)
    {
        prev = current;
        current = current->next;
    }

    if (prev == NULL)
    {
        new_edge->next = Graph->vertices[vertex1];
        Graph->vertices[vertex1] = new_edge;
    }
    else
    {
        prev->next = new_edge;
        new_edge->next = current;
    }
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
    {
        return;
    }
    if (q->front == -1)
    {
        q->front = 0;
    }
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

void my_bfs(graph *Graph, int source, int destination)
{
    queue *q = create_queue();
    Graph->distance[source] = 0;
    Graph->visited[source] = 1;
    enqueue(q, source);
    printf("Iniciando busca em largura a partir de %d\n", source);

    while (!is_empty(q))
    {
        int current = dequeue(q);
        adj_list *adj = Graph->vertices[current];

        while (adj != NULL)
        {
            int neighbor = adj->item;
            if (!Graph->visited[neighbor])
            {
                Graph->visited[neighbor] = 1;
                Graph->distance[neighbor] = Graph->distance[current] + 1;
                Graph->predecessor[neighbor] = current;
                enqueue(q, neighbor);
                printf("Iniciando busca em largura a partir de %d\n", neighbor);
            }
            adj = adj->next;
        }
    }
}

void print_path(graph *Graph, int source, int destination)
{
    if (Graph->distance[destination] == -1)
    {
        printf("Sem caminho entre %d e %d\n", source, destination);
        return;
    }

    int path[MAX];
    int path_length = 0;
    int current = destination;

    while (current != -1)
    {
        path[path_length++] = current;
        current = Graph->predecessor[current];
    }

    printf("Caminho entre %d e %d: ", source, destination);
    for (int i = path_length - 1; i >= 0; i--)
    {
        printf("%d", path[i]);
        if (i > 0)
        {
            printf(" => ");
        }
    }
    printf("\n");
}

void reset_graph(graph *Graph, int V)
{
    for (int i = 0; i < V; i++)
    {
        Graph->visited[i] = 0;
        Graph->distance[i] = -1;
        Graph->predecessor[i] = -1;
    }
}

int main()
{
    int V, A, T;
    scanf("%d %d %d", &V, &A, &T);

    graph *Graph = create_graph(V);

    int O, D;
    for (int i = 0; i < A; i++)
    {
        scanf("%d %d", &O, &D);
        add_edge(Graph, O, D);
    }

    for (int i = 0; i < T; i++)
    {
        printf("\n--------\n");
        scanf("%d %d", &O, &D);
        printf("\nCaso de Teste #%d - BFS(%d)\n\n", i + 1, O);

        reset_graph(Graph, V);
        my_bfs(Graph, O, D);

        printf("\n");
        for (int j = 0; j < V; j++)
        {
            printf("%d | ", j);
            if (Graph->distance[j] != -1)
            {
                printf("%d | ", Graph->distance[j]);
            }
            else
            {
                printf("- | ");
            }
            if (Graph->predecessor[j] != -1)
            {
                printf("%d\n", Graph->predecessor[j]);
            }
            else
            {
                printf("-\n");
            }
        }

        printf("\n");
        print_path(Graph, O, D);
    }

    printf("\n--------\n");

    return 0;
}