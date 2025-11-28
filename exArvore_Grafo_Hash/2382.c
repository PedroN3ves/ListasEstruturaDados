#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct binary_tree
{
    int item;
    int height;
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

bool is_complete(binary_tree *root, int height, int *leaf_height, int *total_nodes)
{
    if (root == NULL)
    {
        return true;
    }
    (*total_nodes)++;

    if (root->left == NULL && root->right == NULL)
    {
        if (*leaf_height == -1)
        {
            *leaf_height = height;
        }
        else if (height != *leaf_height)
        {
            return false;
        }
        return true;
    }

    if (root->left == NULL || root->right == NULL)
    {
        return false;
    }

    return is_complete(root->left, height + 1, leaf_height, total_nodes) && is_complete(root->right, height + 1, leaf_height, total_nodes);
}

void find_single_child(binary_tree *root, int *nodes, int *count)
{
    if (root == NULL)
    {
        return;
    }

    find_single_child(root->left, nodes, count);

    if ((root->left == NULL && root->right != NULL) || (root->left != NULL && root->right == NULL))
    {
        nodes[*count] = root->item;
        (*count)++;
    }

    find_single_child(root->right, nodes, count);
}

int main()
{
    char input[10000];
    fgets(input, sizeof(input), stdin);
    char *ptr = input;
    binary_tree *root = construct_tree(&ptr);

    int leaf_height = -1;
    int total_nodes = 0;
    bool completed = is_complete(root, 0, &leaf_height, &total_nodes);

    if (completed)
    {
        printf("completa\n");
        printf("total de nos: %d\n", total_nodes);
    }
    else
    {
        int nodes[10000];
        int count = 0;
        find_single_child(root, nodes, &count);

        printf("nao completa\n");
        if (count > 0)
        {
            printf("nos com um filho: ");
            for (int i = 0; i < count; i++)
            {
                printf("%d ", nodes[i]);
            }
            printf("\n");
        }
        else
        {
            printf("nos com um filho:\n");
        }
    }

    return 0;
}