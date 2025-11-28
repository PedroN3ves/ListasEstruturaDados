#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#define MAX_STRING 20
#define MAX_STACK 20

typedef struct stack
{
    int current_size;
    int items[MAX_STACK];
} stack;

stack *create_stack()
{
    stack *new_stack = (stack *)malloc(sizeof(stack));
    new_stack->current_size = 0;
    return new_stack;
}

int isempty(stack *s)
{
    return ((s->current_size) == 0);
}

void push(stack *s, int item)
{
    if (s->current_size == MAX_STACK)
    {
        return;
    }
    else
    {
        s->items[s->current_size++] = item;
    }
}

int pop(stack *s)
{
    if (isempty(s))
    {
        return -1;
    }
    else
    {
        return s->items[--s->current_size];
    }
}

void sum(stack *s)
{
    if (isempty(s))
    {
        printf("%d\n", 0);
        return;
    }

    int summation = 0;
    for (int i = 0; i < s->current_size; i++)
    {
        summation += s->items[i];
    }
    printf("%d\n", summation);
}

void myPow(stack *s)
{
    if (isempty(s))
    {
        printf("\n");
        return;
    }
    for (int i = 0; i < s->current_size; i++)
    {
        printf("%.0lf ", pow(s->items[i], 2));
    }
    printf("\n");
}

void average(stack *s)
{
    if (isempty(s))
    {
        printf("%.2lf\n", 0.00);
        return;
    }

    double summation = 0;
    int i;
    for (i = 0; i < s->current_size; i++)
    {
        summation += (double)s->items[i];
    }
    double aux = (double)(summation / s->current_size);
    printf("%.2lf\n", aux);
}

void print_stack(stack *s)
{
    if (isempty(s))
    {
        printf("\n");
    }
    else
    {
        for (int j = 0; j < s->current_size; j++)
        {
            printf("%d ", s->items[j]);
        }
        printf("\n");
    }
}

void inputs()
{
    stack *myStack = create_stack();
    int item;
    char input[MAX_STRING];
    char *function;
    char *item_c;

    while (1)
    {
        fgets(input, MAX_STRING, stdin);
        input[strcspn(input, "\n")] = '\0';

        function = strtok(input, " ");
        item_c = strtok(NULL, " ");

        if (strcmp(function, "push") == 0)
        {
            item = atoi(item_c);
            push(myStack, item);
        }
        else if (strcmp(function, "pop") == 0)
        {
            pop(myStack);
        }
        else if (strcmp(function, "sum") == 0)
        {
            sum(myStack);
        }
        else if (strcmp(function, "print") == 0)
        {
            print_stack(myStack);
        }
        else if (strcmp(function, "pow") == 0)
        {
            myPow(myStack);
        }
        else if (strcmp(function, "average") == 0)
        {
            average(myStack);
        }
        else if (strcmp(function, "exit") == 0)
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