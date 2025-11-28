#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#define MAX 255

typedef struct node
{
    char item;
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

int isempty(stack *stack)
{
    return (stack->top == NULL);
}

void push(stack *stack, char item)
{
    node *new_top = (node *)malloc(sizeof(node));
    new_top->item = item;
    new_top->next = stack->top;
    stack->top = new_top;
    return;
}

char pop(stack *stack)
{
    if (isempty(stack))
    {
        return '\0';
    }
    node *aux = stack->top;
    char item = aux->item;
    stack->top = stack->top->next;
    free(aux);
    return item;
}

bool isbalanced(char *c)
{
    stack *myStack = create_stack();

    for (int i = 0; c[i] != '\0'; i++)
    {
        if (isspace(c[i]))
        {
            continue;
        }
        switch (c[i])
        {
        case '(':
            push(myStack, c[i]);
            break;

        case ')':
            if (pop(myStack) != '(')
            {
                return false;
            }
            break;

        case '[':
            push(myStack, c[i]);
            break;

        case ']':
            if (pop(myStack) != '[')
            {
                return false;
            }
            break;

        default:
            break;
        }
    }

    bool evaluator = isempty(myStack);
    free(myStack);
    return evaluator;
}

int main()
{
    int n;
    char c[MAX];
    scanf("%d", &n);
    getchar();

    for (int i = 0; i < n; i++)
    {
        if (fgets(c, MAX, stdin))
        {
            c[strcspn(c, "\n")] = '\0';
            if (isbalanced(c) == true)
            {
                printf("Yes\n");
            }
            else
            {
                printf("No\n");
            }
        }
    }

    return 0;
}