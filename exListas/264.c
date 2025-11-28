#include <stdio.h>
#include <stdlib.h>

typedef struct node
{
    int item;
    struct node *next;
} node;

node *create_linked_list()
{
    return NULL;
}

node *add(node *head, int item)
{
    node *new_node = (node *)malloc(sizeof(node));
    new_node->item = item;
    new_node->next = NULL;

    if (head == NULL)
    {
        return new_node;
    }

    node *current = head;
    while (current->next != NULL)
    {
        current = current->next;
    }

    current->next = new_node;

    return head;
}

node *invert_linked_list(node *head)
{
    if (head == NULL)
    {
        return NULL;
    }

    node *previous = NULL;
    node *current = head;
    node *aux_next;

    while (current != NULL)
    {
        aux_next = current->next;

        current->next = previous;

        previous = current;
        current = aux_next;
    }

    return previous;
}

void print_linked_list(node *head)
{
    while (head != NULL)
    {
        printf("%d ", head->item);
        head = head->next;
    }
}

int main()
{
    int item;
    node *list = create_linked_list();
    while (scanf("%d", &item) != EOF)
    {
        list = add(list, item);
    }

    list = invert_linked_list(list);
    print_linked_list(list);

    return 0;
}