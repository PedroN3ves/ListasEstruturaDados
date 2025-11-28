#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#define MAX 10000

typedef struct stack
{
    int current_size;
    int items[MAX];
    int max_items[MAX];
    int min_items[MAX];
} stack;

stack *create_stack()
{
    stack *new_stack = (stack *)malloc(sizeof(stack));
    new_stack->current_size = 0;
    return new_stack;
}

bool isempty(stack *s)
{
    return (s->current_size == 0);
}

void push(stack *s, int item)
{
    if (s->current_size >= MAX)
    {
        return;
    }
    s->items[s->current_size] = item;

    if (s->current_size == 0)
    {
        s->max_items[s->current_size] = item;
        s->min_items[s->current_size] = item;
    }
    else
    {
        if (item > s->max_items[s->current_size - 1])
        {
            s->max_items[s->current_size] = item;
        }
        else
        {
            s->max_items[s->current_size] = s->max_items[s->current_size - 1];
        }

        if (item < s->min_items[s->current_size - 1])
        {
            s->min_items[s->current_size] = item;
        }
        else
        {
            s->min_items[s->current_size] = s->min_items[s->current_size - 1];
        }
    }

    s->current_size++;
}

int pop(stack *s)
{
    if (isempty(s))
    {
        return -1;
    }
    return s->items[--s->current_size];
}

int my_abs(stack *s)
{
    if (isempty(s))
    {
        return -1;
    }
    int max = s->max_items[s->current_size - 1];
    int min = s->min_items[s->current_size - 1];
    return max - min;
}

void inputs()
{
    stack *myStack = create_stack();
    int item;
    char input[MAX];
    char *function;
    char *number;

    while (fgets(input, MAX, stdin) != NULL)
    {
        input[strcspn(input, "\n")] = '\0';

        function = strtok(input, " ");
        number = strtok(NULL, " ");

        if (strcmp(function, "push") == 0)
        {
            item = atoi(number);
            push(myStack, item);
        }
        else if (strcmp(function, "pop") == 0)
        {
            printf("%d\n", pop(myStack));
        }
        else if (strcmp(function, "abs") == 0)
        {
            printf("%d\n", my_abs(myStack));
        }
    }
}

int main()
{
    inputs();

    return 0;
}