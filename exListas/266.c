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
    new_node->next = head;
    return new_node;
}

node *divide(node *head)
{
    if (head == NULL || head->next == NULL)
    {
        return NULL;
    }

    node *f = head->next;
    node *s = head;

    while (f != NULL && f->next != NULL)
    {
        f = f->next->next;
        s = s->next;
    }

    node *second_list = s->next;
    s->next = NULL;

    return second_list;
}

node *merge(node *first, node *second)
{
    if (first == NULL)
    {
        return second;
    }
    if (second == NULL)
    {
        return first;
    }

    if (first->item < second->item)
    {
        first->next = merge(first->next, second);
        return first;
    }
    else
    {
        second->next = merge(first, second->next);
        return second;
    }
}

node *merge_sort(node *head)
{
    if (head == NULL || head->next == NULL)
    {
        return head;
    }

    node *second_list = divide(head);

    head = merge_sort(head);
    second_list = merge_sort(second_list);

    return merge(head, second_list);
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

    list = merge_sort(list);
    print_linked_list(list);

    return 0;
}