#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 20

typedef struct node
{
    int item;
    struct node *next;
} node;

typedef struct stack
{
    node *top;
} stack;

stack *create_stack()
{
    stack *new_stack = (stack *)malloc(sizeof(stack));
    new_stack->top = NULL;
    return new_stack;
}

int isempty(stack *s)
{
    return ((s->top) == NULL);
}

void print_stack(stack *s)
{
    node *current = s->top;
    while (current != NULL)
    {
        if (current->next != NULL)
        {
            printf("%d ", current->item);
        }
        else
        {
            printf("%d", current->item);
        }
        current = current->next;
    }
    printf("\n");
}

void *push(stack *s, int item)
{
    node *new_node = (node *)malloc(sizeof(node));
    new_node->item = item;
    new_node->next = s->top;
    s->top = new_node;
    print_stack(s);
}

void *pop(stack *s)
{
    if (isempty(s))
    {
        return;
    }
    node *aux = s->top;
    s->top = s->top->next;
    free(aux);
    print_stack(s);
}

void inputs()
{
    stack *myStack = create_stack();
    int item;
    char input[MAX];
    char *function;
    char *item_c;

    while (1)
    {
        fgets(input, MAX, stdin);
        input[strcspn(input, "\n")] = '\0';

        function = strtok(input, " ");
        item_c = strtok(NULL, " ");

        if (strcmp(function, "Empilhar") == 0)
        {
            item = atoi(item_c);
            push(myStack, item);
        }
        else if (strcmp(function, "Desempilhar") == 0)
        {
            pop(myStack);
        }
        else if (strcmp(function, "Fim") == 0)
        {
            return;
        }
    }
}

int main()
{
    inputs();

    return 0;
}