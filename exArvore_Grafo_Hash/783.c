#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct binary_search_tree
{
    int item;
    struct binary_search_tree *left;
    struct binary_search_tree *right;
} binary_search_tree;

binary_search_tree *create_bst(int item)
{
    binary_search_tree *new_bst = (binary_search_tree *)malloc(sizeof(binary_search_tree));
    new_bst->item = item;
    new_bst->left = NULL;
    new_bst->right = NULL;
    return new_bst;
}

bool is_empty(binary_search_tree *bst)
{
    return bst == NULL;
}

binary_search_tree *insert_value(binary_search_tree *bst, int value)
{
    if (is_empty(bst))
    {
        return create_bst(value);
    }

    if (value < bst->item)
    {
        bst->left = insert_value(bst->left, value);
    }
    else
    {
        bst->right = insert_value(bst->right, value);
    }

    return bst;
}

void print_bst(binary_search_tree *bst)
{
    if (is_empty(bst))
    {
        printf(" () ");
        return;
    }

    printf(" ( %d ", bst->item);
    print_bst(bst->left);
    print_bst(bst->right);
    printf(") ");
}

int main()
{
    binary_search_tree *bst = NULL;
    int value;

    while (scanf("%d", &value) != EOF)
    {
        printf("\n----\nAdicionando %d\n  ", value);
        bst = insert_value(bst, value);
        print_bst(bst);
    }
    printf("\n----\n");

    return 0;
}
