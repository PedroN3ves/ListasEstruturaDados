#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

void zero_counter(node *head)
{
    int begin = 0, end = 0;
    int aux1 = -1, aux2 = -1;
    int index = 0;

    while (head != NULL)
    {
        if (head->item == 0)
        {
            if (aux1 == -1)
            {
                aux1 = index;
            }
            aux2 = index;
        }
        else
        {
            if ((aux2 - aux1) > (end - begin))
            {
                end = aux2;
                begin = aux1;
            }
            aux1 = aux2 = -1;
        }

        index++;
        head = head->next;
    }

    if ((aux2 - aux1) > (end - begin))
    {
        end = aux2;
        begin = aux1;
    }

    printf("%d %d", begin, end);
}

int main()
{
    char c[100];

    while (scanf("%s", c) != EOF && strcmp(c, "0") != 0)
    {
        node *list = create_linked_list();
        int i = 0;
        while (c[i] != '\0')
        {
            list = add(list, c[i] - '0');
            i++;
        }
        zero_counter(list);
        printf("\n");
    }

    return 0;
}