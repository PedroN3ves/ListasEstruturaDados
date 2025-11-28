#include <stdio.h>
#include <stdlib.h>

typedef struct node
{
    int key;
    struct node *next;
} node;

typedef struct hash_table
{
    int size;
    node **buckets;
} hash_table;

hash_table create_hash_table(int M)
{
    hash_table ht;
    ht.size = M;
    ht.buckets = (node **)calloc(M, sizeof(node *));
    return ht;
}

node *create_node(int key)
{
    node *new_node = (node *)malloc(sizeof(node));
    new_node->key = key;
    new_node->next = NULL;
    return new_node;
}

int h(int key, int size)
{
    return key % size;
}

void put(hash_table ht, int key)
{
    int index = h(key, ht.size);
    node *new_node = create_node(key);

    if (ht.buckets[index] == NULL)
    {
        ht.buckets[index] = new_node;
        return;
    }
    node *current = ht.buckets[index];
    while (current->next != NULL)
    {
        current = current->next;
    }
    current->next = new_node;
}

void print_hash(hash_table ht)
{
    for (int i = 0; i < ht.size; i++)
    {
        printf("%d -> ", i);
        node *current = ht.buckets[i];
        while (current != NULL)
        {
            printf("%d -> ", current->key);
            current = current->next;
        }
        printf("\\\n");
    }
}

int main()
{
    int N, M, C, key;
    scanf("%d", &N);

    for (int i = 0; i < N; i++)
    {
        scanf("%d %d", &M, &C);
        hash_table ht = create_hash_table(M);

        for (int j = 0; j < C; j++)
        {
            scanf("%d", &key);
            put(ht, key);
        }

        print_hash(ht);

        if (i != N - 1)
        {
            printf("\n");
        }
    }

    return 0;
}