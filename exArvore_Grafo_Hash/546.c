#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

typedef struct node
{
    int key;
    struct node *left;
    struct node *right;
} node;

typedef struct binary_search_tree
{
    node *root;
} binary_search_tree;

binary_search_tree *create_bst()
{
    binary_search_tree *new_tree = (binary_search_tree *)malloc(sizeof(binary_search_tree));
    new_tree->root = NULL;
    return new_tree;
}

node *create_node(int item)
{
    node *new_node = (node *)malloc(sizeof(node));
    new_node->key = item;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

void skip_null_node(char **str)
{
    while (**str == ' ')
    {
        (*str)++;
    }
}

node *construct_tree(char **str)
{
    skip_null_node(str);

    if (**str != '(')
    {
        return NULL;
    }
    (*str)++;
    skip_null_node(str);

    if (**str == ')')
    {
        (*str)++;
        return NULL;
    }
    skip_null_node(str);

    int num = atoi(*str);
    while (**str >= '0' && **str <= '9')
    {
        (*str)++;
    }
    skip_null_node(str);

    node *root = create_node(num);
    root->left = construct_tree(str);
    root->right = construct_tree(str);

    skip_null_node(str);
    if (**str != ')')
    {
        return NULL;
    }
    (*str)++;
    return root;
}

bool is_bst(node *node, int min, int max)
{
    if (node == NULL)
    {
        return true;
    }

    if (node->key <= min || node->key >= max)
    {
        return false;
    }

    return is_bst(node->left, min, node->key) && is_bst(node->right, node->key, max);
}

int main()
{
    char input[10000];
    scanf("%[^n]", input);
    char *str = input;

    binary_search_tree *tree = create_bst();
    tree->root = construct_tree(&str);

    if (is_bst(tree->root, INT_MIN, INT_MAX))
    {
        printf("VERDADEIRO\n");
    }
    else
    {
        printf("FALSO\n");
    }

    return 0;
}