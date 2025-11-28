#include <stdio.h>
#include <stdlib.h>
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

int isempty(stack *s)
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

void DecToHex(int n)
{
    int n_hex;
    stack *s = create_stack();

    if (n == 0)
    {
        printf("%d", 0);
        return;
    }

    while (n > 0)
    {
        push(s, n % 16);
        n = n / 16;
    }

    while (!isempty(s))
    {
        n_hex = pop(s);
        if (n_hex < 10)
        {
            printf("%d", n_hex);
        }
        else
        {
            switch (n_hex)
            {
            case 10:
                printf("A");
                break;

            case 11:
                printf("B");
                break;

            case 12:
                printf("C");
                break;

            case 13:
                printf("D");
                break;

            case 14:
                printf("E");
                break;

            case 15:
                printf("F");
                break;

            default:
                break;
            }
        }
    }
}

int main()
{
    int n;
    scanf("%d", &n);
    DecToHex(n);

    return 0;
}