#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct binary_tree
{
    int item;
    struct binary_tree *left;
    struct binary_tree *right;
} binary_tree;

binary_tree *create_binary_tree(int item, binary_tree *left, binary_tree *right)
{
    binary_tree *new_binary_tree = (binary_tree *)malloc(sizeof(binary_tree));
    new_binary_tree->item = item;
    new_binary_tree->left = left;
    new_binary_tree->right = right;
    return new_binary_tree;
}

void skip_null_node(char **str)
{
    while (**str == ' ')
    {
        (*str)++;
    }
}

binary_tree *construct_tree(char **str)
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

    int num = atoi(*str);
    while (**str >= '0' && **str <= '9')
    {
        (*str)++;
    }
    skip_null_node(str);

    binary_tree *left = construct_tree(str);
    skip_null_node(str);
    binary_tree *right = construct_tree(str);
    skip_null_node(str);

    if (**str != ')')
    {
        return NULL;
    }
    (*str)++;

    return create_binary_tree(num, left, right);
}

bool is_empty(binary_tree *bt)
{
    return bt == NULL;
}

bool find_item_depth(binary_tree *bt, int item, int depth, int *find_depth)
{
    if (is_empty(bt))
    {
        return false;
    }

    if (bt->item == item)
    {
        *find_depth = depth;
        return true;
    }

    if (find_item_depth(bt->left, item, depth + 1, find_depth))
    {
        return true;
    }

    return find_item_depth(bt->right, item, depth + 1, find_depth);
}

int main()
{
    char input[10000];
    int N;

    scanf("%[^\n]", input);
    scanf("%d", &N);

    char *ptr = input;
    binary_tree *root = construct_tree(&ptr);

    int depth = -1;
    bool found = find_item_depth(root, N, 0, &depth);

    if (found)
    {
        printf("ESTA NA ARVORE\n");
        printf("%d\n", depth);
    }
    else
    {
        printf("NAO ESTA NA ARVORE\n-1\n");
    }

    return 0;
}