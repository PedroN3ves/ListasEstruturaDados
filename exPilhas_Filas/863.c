#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#define MAX 10000

typedef struct stack
{
    int current_size;
    int items[MAX];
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
    if (s->current_size == MAX)
    {
        return;
    }
    else
    {
        s->items[s->current_size++] = item;
    }
}

void pop(stack *s)
{
    if (isempty(s))
    {
        return;
    }
    else
    {
        s->items[--s->current_size];
    }
}

int stack_size(stack *s)
{
    return s->current_size;
}

void erase(stack *s)
{
    s->current_size = 0;
}

void inputs()
{
    stack *back;
    stack *forward;
    char input[MAX];
    int counter = 0;

    while (fgets(input, MAX, stdin) != NULL)
    {
        input[strcspn(input, "\n")] = '\0';

        if (strlen(input) == 0)
        {
            return;
        }

        if (strcmp(input, "ENTER") == 0)
        {
            counter++;
            if (counter == 1)
            {
                back = create_stack();
                forward = create_stack();
            }
            else
            {
                push(back, 1);
                erase(forward);
            }
        }
        else if (strcmp(input, "BACK") == 0)
        {
            pop(back);
            push(forward, 1);
        }
        else if (strcmp(input, "FORWARD") == 0)
        {
            push(back, 1);
            erase(forward);
        }
    }

    printf("BACK: %d\n", stack_size(back));
    printf("FORWARD: %d", stack_size(forward));
}

int main()
{
    inputs();

    return 0;
}