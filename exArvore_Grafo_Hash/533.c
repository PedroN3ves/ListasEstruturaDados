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
    int count;
    node **buckets;
} hash_table;

hash_table create_hash_table(int m)
{
    hash_table ht;
    ht.size = m;
    ht.count = 0;
    ht.buckets = (node **)calloc(m, sizeof(node *));
    return ht;
}

node *create_node(int item)
{
    node *new_node = (node *)malloc(sizeof(node));
    new_node->item = item;
    new_node->next = NULL;
    return new_node;
}

int h(int k, int m)
{
    return k % m;
}

bool alpha(hash_table *ht)
{
    return ((double)ht->count / ht->size) >= 0.75;
}

void rehash(hash_table *ht)
{
    int new_size = 2 * ht->size - 1;
    node **new_buckets = (node **)calloc(new_size, sizeof(node *));

    for (int i = 0; i < ht->size; i++)
    {
        node *current = ht->buckets[i];
        while (current != NULL)
        {
            node *next = current->next;
            int new_index = h(current->item, new_size);

            current->next = new_buckets[new_index];
            new_buckets[new_index] = current;

            current = next;
        }
        ht->buckets[i] = NULL;
    }

    free(ht->buckets);
    ht->buckets = new_buckets;
    ht->size = new_size;
}

bool add(hash_table *ht, int k, int *comparisons)
{
    *comparisons = 0;
    int index = h(k, ht->size);

    node *current = ht->buckets[index];
    while (current != NULL)
    {
        (*comparisons)++;
        if (current->item == k)
        {
            return false;
        }
        current = current->next;
    }

    node *new_node = create_node(k);
    new_node->next = ht->buckets[index];
    ht->buckets[index] = new_node;
    ht->count++;

    if (alpha(ht))
    {
        rehash(ht);
    }

    return true;
}

bool del(hash_table *ht, int k, int *comparisons)
{
    *comparisons = 0;
    int index = h(k, ht->size);
    node *previous = NULL;
    node *current = ht->buckets[index];

    while (current != NULL)
    {
        (*comparisons)++;
        if (current->item == k)
        {
            if (previous == NULL)
            {
                ht->buckets[index] = current->next;
            }
            else
            {
                previous->next = current->next;
            }
            free(current);
            ht->count--;
            return true;
        }
        previous = current;
        current = current->next;
    }
    return false;
}

bool has(hash_table *ht, int k, int *comparisons)
{
    *comparisons = 0;
    int index = h(k, ht->size);
    node *current = ht->buckets[index];

    while (current != NULL)
    {
        (*comparisons)++;
        if (current->item == k)
        {
            return true;
        }
        current = current->next;
    }
    return false;
}

void prt(hash_table *ht, int op_i)
{
    int max_length = 0;
    int non_empty = 0;

    for (int i = 0; i < ht->size; i++)
    {
        int length = 0;
        node *current = ht->buckets[i];

        while (current != NULL)
        {
            length++;
            current = current->next;
        }

        if (length > 0)
            non_empty++;
        if (length > max_length)
            max_length = length;
    }

    printf("%d %d %d %d\n", op_i, ht->size, ht->count, max_length);
}

void inputs()
{
    hash_table ht = create_hash_table(7);
    int op_number = 0;
    char command[10000];
    int k, cmp;

    while (scanf("%s", command) != EOF)
    {
        if (strcmp(command, "ADD") == 0)
        {
            scanf("%d", &k);
            bool value = add(&ht, k, &cmp);
            printf("%d %d %d\n", op_number, value ? 1 : 0, cmp);
        }
        else if (strcmp(command, "DEL") == 0)
        {
            scanf("%d", &k);
            bool value = del(&ht, k, &cmp);
            printf("%d %d %d\n", op_number, value ? 1 : 0, cmp);
        }
        else if (strcmp(command, "HAS") == 0)
        {
            scanf("%d", &k);
            bool value = has(&ht, k, &cmp);
            printf("%d %d %d\n", op_number, value ? 1 : 0, cmp);
        }
        else if (strcmp(command, "PRT") == 0)
        {
            prt(&ht, op_number);
        }
        op_number++;
    }
}

int main()
{
    inputs();

    return 0;
}