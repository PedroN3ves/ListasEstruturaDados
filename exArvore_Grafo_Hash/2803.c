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
    while ((**str == '-') || (**str >= '0' && **str <= '9'))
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

binary_tree *find_node(binary_tree *root, int value)
{
    if (root == NULL)
    {
        return NULL;
    }
    if (root->item == value)
    {
        return root;
    }
    binary_tree *left_result = find_node(root->left, value);
    if (left_result != NULL)
    {
        return left_result;
    }
    return find_node(root->right, value);
}

void tree_to_string(binary_tree *tree, char *buffer, int *pos)
{
    if (tree == NULL)
    {
        buffer[(*pos)++] = '(';
        buffer[(*pos)++] = ')';
        return;
    }
    buffer[(*pos)++] = '(';
    char num_str[20];
    sprintf(num_str, "%d", tree->item);
    int i = 0;
    while (num_str[i] != '\0')
    {
        buffer[(*pos)++] = num_str[i];
        i++;
    }
    tree_to_string(tree->left, buffer, pos);
    tree_to_string(tree->right, buffer, pos);
    buffer[(*pos)++] = ')';
}

char *tree_to_parenthesis(binary_tree *tree)
{
    char *buffer = (char *)malloc(100000 * sizeof(char));
    int pos = 0;
    tree_to_string(tree, buffer, &pos);
    buffer[pos] = '\0';
    return buffer;
}

int main()
{
    char input[10000];
    binary_tree *matrix = NULL;
    bool first_tree = true;

    while (1)
    {
        fgets(input, sizeof(input), stdin);
        size_t len = strlen(input);

        if (len > 0 && input[len - 1] == '\n')
        {
            input[len - 1] = '\0';
        }
        if (strcmp(input, "()") == 0)
        {
            break;
        }
        char *ptr = input;
        binary_tree *new_tree = construct_tree(&ptr);
        if (first_tree)
        {
            matrix = new_tree;
            first_tree = false;
        }
        else
        {
            if (matrix != NULL && new_tree != NULL)
            {
                binary_tree *node = find_node(matrix, new_tree->item);
                if (node != NULL)
                {
                    node->left = new_tree->left;
                    node->right = new_tree->right;
                }
            }
        }
    }

    char *result = (char *)malloc(100000 * sizeof(char));
    int pos = 0;
    tree_to_string(matrix, result, &pos);
    result[pos] = '\0';

    printf("%s\n", result);

    return 0;
}