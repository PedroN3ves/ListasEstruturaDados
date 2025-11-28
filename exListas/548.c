#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node_list
{
    int item;
    struct node_list *next;
} node_list;

typedef struct node_stack
{
    node_list *list;
    struct node_stack *next;
} node_stack;

typedef struct stack
{
    node_stack *top;
} stack;

stack *create_stack()
{
    stack *new_stack = (stack *)malloc(sizeof(stack));
    new_stack->top = NULL;
    return new_stack;
}

node_list *create_linked_list()
{
    return NULL;
}

node_list *add(node_list *head, int item)
{
    node_list *new_node = (node_list *)malloc(sizeof(node_list));
    new_node->item = item;
    new_node->next = NULL;

    if (head == NULL)
    {
        return new_node;
    }

    node_list *current = head;
    while (current->next != NULL)
    {
        current = current->next;
    }

    current->next = new_node;

    return head;
}

void push(stack *stack, node_list *list)
{
    node_stack *new_top = (node_stack *)malloc(sizeof(node_stack));
    new_top->list = list;
    new_top->next = stack->top;
    stack->top = new_top;
}

int isEmpty(stack *stack)
{
    return (stack->top == NULL);
}

void print_linked_list(node_list *head)
{
    while (head != NULL)
    {
        if (head->next == NULL)
        {
            printf("%d", head->item);
            head = head->next;
        }
        else
        {
            printf("%d ", head->item);
            head = head->next;
        }
    }
    printf("\n");
}

node_list *pop(stack *stack)
{
    if (isEmpty(stack))
    {
        printf("EMPTY STACK\n");
        return NULL;
    }

    node_stack *temp = stack->top;
    node_list *list = temp->list;
    stack->top = stack->top->next;
    free(temp);
    return list;
}

int main()
{
    stack *stack = create_stack();

    char function[10];
    int item;

    while (scanf("%s", function) != EOF)
    {
        if (strcmp(function, "PUSH") == 0)
        {
            node_list *new_list = create_linked_list();
            while (scanf("%d", &item) == 1)
            {
                new_list = add(new_list, item);
            }
            push(stack, new_list);
        }
        else if (strcmp(function, "POP") == 0)
        {
            node_list *list_out = pop(stack);
            if (list_out != NULL)
            {
                print_linked_list(list_out);
            }
        }
    }

    return 0;
}