#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node
{
    char item;
    int frequency;
    struct node *next;
} node;

node *create_linked_list()
{
    return NULL;
}

node *add(node *head, char item)
{
    node *new_node = (node *)malloc(sizeof(node));
    new_node->item = item;
    new_node->frequency = 0;
    new_node->next = head;
    return new_node;
}

node *frequency_counter(node *head, char item)
{
    node *current = head;
    while (current != NULL)
    {
        if (current->item == item)
        {
            current->frequency++;
            return head;
        }
        current = current->next;
    }
    return head;
}

void print_linked_list(node *head)
{
    while (head != NULL)
    {
        if (head->frequency != 0)
        {
            printf("%c %d\n", head->item, head->frequency);
        }
        head = head->next;
    }
}

int main()
{
    node *list = create_linked_list();
    char c;

    for (int i = 0; i < 256; i++)
    {
        c = i;
        list = add(list, c);
    }

    while ((c = getchar()) != EOF && c != '\n')
    {
        list = frequency_counter(list, c);
    }
    print_linked_list(list);

    return 0;
}