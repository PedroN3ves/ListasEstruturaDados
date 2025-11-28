#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

typedef struct node
{
    int item;
    struct node *next;
} node;

node *add_node(node *head, int item)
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

node *read_number()
{
    node *head = NULL;
    char line[100];

    while (fgets(line, sizeof(line), stdin))
    {
        if (line[0] == '+' || line[0] == '=')
        {
            break;
        }

        char *token = strtok(line, " \n");
        while (token != NULL)
        {
            if (isdigit(token[0]))
            {
                int item = token[0] - '0';
                head = add_node(head, item);
            }
            token = strtok(NULL, " \n");
        }
    }

    return head;
}

int get_length(node *head)
{
    int length = 0;
    while (head != NULL)
    {
        length++;
        head = head->next;
    }
    return length;
}

node *reverse_list(node *head)
{
    node *prev = NULL;
    node *current = head;
    node *next = NULL;

    while (current != NULL)
    {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }

    return prev;
}

node *add_numbers(node *num1, node *num2)
{
    int len1 = get_length(num1);
    int len2 = get_length(num2);

    if (len1 < len2)
    {
        int diff = len2 - len1;
        node *new_num1 = NULL;
        for (int i = 0; i < diff; i++)
        {
            new_num1 = add_node(new_num1, 0);
        }
        node *current = num1;
        while (current != NULL)
        {
            new_num1 = add_node(new_num1, current->item);
            current = current->next;
        }
        num1 = new_num1;
    }
    else if (len2 < len1)
    {
        int diff = len1 - len2;
        node *new_num2 = NULL;
        for (int i = 0; i < diff; i++)
        {
            new_num2 = add_node(new_num2, 0);
        }
        node *current = num2;
        while (current != NULL)
        {
            new_num2 = add_node(new_num2, current->item);
            current = current->next;
        }
        num2 = new_num2;
    }

    num1 = reverse_list(num1);
    num2 = reverse_list(num2);

    node *result = NULL;
    int carry = 0;
    node *current1 = num1;
    node *current2 = num2;

    while (current1 != NULL || current2 != NULL || carry != 0)
    {
        int sum = carry;

        if (current1 != NULL)
        {
            sum += current1->item;
            current1 = current1->next;
        }

        if (current2 != NULL)
        {
            sum += current2->item;
            current2 = current2->next;
        }

        carry = sum / 10;
        int item = sum % 10;

        node *new_node = (node *)malloc(sizeof(node));
        new_node->item = item;
        new_node->next = result;
        result = new_node;
    }

    num1 = reverse_list(num1);
    num2 = reverse_list(num2);

    while (result != NULL && result->item == 0 && result->next != NULL)
    {
        node *temp = result;
        result = result->next;
        free(temp);
    }

    return result;
}

void print_number(node *head)
{
    if (head == NULL)
    {
        printf("Lista vazia!\n");
        return;
    }

    node *current = head;
    while (current != NULL)
    {
        printf("%d", current->item);
        if (current->next != NULL)
        {
            printf(" ");
        }
        current = current->next;
    }
    printf("\n");
}

int main()
{
    node *num1 = NULL, *num2 = NULL;

    num1 = read_number();

    num2 = read_number();

    node *result = add_numbers(num1, num2);

    print_number(result);

    return 0;
}