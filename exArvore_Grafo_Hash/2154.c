#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct node
{
    int item;
    struct node *next;
} node;

typedef struct hash_table
{
    int size;
    node **buckets;
} hash_table;

hash_table create_hash_table(int m)
{
    hash_table ht;
    ht.size = m;
    ht.buckets = (node **)calloc(m, sizeof(node *));
    return ht;
}

node *create_node(int k)
{
    node *new_node = (node *)malloc(sizeof(node));
    new_node->item = k;
    new_node->next = NULL;
    return new_node;
}

int h(int k, int size)
{
    return k % size;
}

void put(hash_table ht, int k)
{
    int index = h(k, ht.size);
    node *new_node = create_node(k);
    node *current = ht.buckets[index];
    node *previous = NULL;

    while (current != NULL && current->item < k)
    {
        previous = current;
        current = current->next;
    }

    if (previous == NULL)
    {
        new_node->next = ht.buckets[index];
        ht.buckets[index] = new_node;
    }
    else
    {
        previous->next = new_node;
        new_node->next = current;
    }
}

void my_remove(hash_table ht, int k)
{
    int index = h(k, ht.size);
    node *previous = NULL;
    node *current = ht.buckets[index];

    while (current != NULL && current->item != k)
    {
        previous = current;
        current = current->next;
    }

    if (current != NULL)
    {
        if (previous == NULL)
        {
            ht.buckets[index] = current->next;
        }
        else
        {
            previous->next = current->next;
        }
        free(current);
    }
}

void search(hash_table ht, int k)
{
    int index = h(k, ht.size);
    node *current = ht.buckets[index];
    int total_elements = 0;
    int accessed_elements = 0;
    bool found;

    for (int i = 0; i < ht.size; i++)
    {
        node *temp = ht.buckets[i];
        while (temp != NULL)
        {
            total_elements++;
            temp = temp->next;
        }
    }

    found = false;
    while (current != NULL)
    {
        accessed_elements++;
        if (current->item == k)
        {
            found = true;
            break;
        }
        current = current->next;
    }

    printf("BUSCA POR %d\n", k);
    printf("numero de elementos da tabela hash: %d\n", total_elements);
    if (found == true)
    {
        printf("elemento %d encontrado!\n", k);
    }
    else
    {
        printf("elemento nao encontrado!\n");
    }
    printf("numero de elementos acessados na tabela hash: %d\n", accessed_elements);
}

void print_hash(hash_table ht)
{
    printf("imprimindo tabela hash:\n");
    for (int i = 0; i < ht.size; i++)
    {
        printf("[%d]:", i);
        node *current = ht.buckets[i];
        if (current == NULL)
        {
            printf("Lista vazia!\n");
        }
        else
        {
            while (current != NULL)
            {
                printf("%d=>", current->item);
                current = current->next;
            }
            printf("\n");
        }
    }
}

void inputs()
{
    int m;
    scanf("%d", &m);
    hash_table ht = create_hash_table(m);
    char command[2];
    int k;

    while (1)
    {
        scanf("%s", command);
        if (strcmp(command, "a") == 0)
        {
            scanf("%d", &k);
            put(ht, k);
        }
        else if (strcmp(command, "r") == 0)
        {
            scanf("%d", &k);
            my_remove(ht, k);
        }
        else if (strcmp(command, "i") == 0)
        {
            print_hash(ht);
        }
        else if (strcmp(command, "p") == 0)
        {
            scanf("%d", &k);
            search(ht, k);
        }
        else if (strcmp(command, "f") == 0)
        {
            break;
        }
    }
}

int main()
{
    inputs();

    return 0;
}