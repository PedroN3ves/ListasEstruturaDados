#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX 100
#define NAME 16

typedef struct vertex
{
    char name[NAME];
    bool active;
    int out_level;
} vertex;

vertex vertices[MAX];
bool adj[MAX][MAX];
int total = 0;

int get_create(char name[])
{
    for (int i = 0; i < total; i++)
    {
        if (strcmp(vertices[i].name, name) == 0)
        {
            return i;
        }
    }
    strcpy(vertices[total].name, name);
    vertices[total].active = true;
    vertices[total].out_level = 0;
    return total++;
}

void reset_graph()
{
    for (int i = 0; i < MAX; i++)
    {
        for (int j = 0; j < MAX; j++)
        {
            adj[i][j] = 0;
        }
    }
}

bool is_leaf(int i)
{
    return vertices[i].active && vertices[i].out_level == 0;
}

void remove_leaf(int idx)
{
    vertices[idx].active = false;
    for (int i = 0; i < total; i++)
    {
        if (adj[i][idx])
        {
            adj[i][idx] = false;
            vertices[i].out_level--;
        }
    }
}

void bubble_sort(char names[][NAME], int size)
{
    char temp[NAME];
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = i + 1; j < size; j++)
        {
            if (strcmp(names[i], names[j]) > 0)
            {
                strcpy(temp, names[i]);
                strcpy(names[i], names[j]);
                strcpy(names[j], temp);
            }
        }
    }
}

int main()
{
    int n;
    while (scanf("%d", &n) != EOF)
    {
        reset_graph();
        for (int i = 0; i < n; i++)
        {
            char from[NAME], to[NAME];
            scanf("%s %s", from, to);
            int u = get_create(from);
            int v = get_create(to);
            if (!adj[u][v])
            {
                adj[u][v] = true;
                vertices[u].out_level++;
            }
        }

        while (1)
        {
            char leafs[MAX][NAME];
            int size = 0;

            for (int i = 0; i < total; i++)
            {
                if (is_leaf(i))
                {
                    strcpy(leafs[size++], vertices[i].name);
                }
            }

            if (size == 0)
            {
                break;
            }

            bubble_sort(leafs, size);

            for (int i = 0; i < size; i++)
            {
                printf("%s\n", leafs[i]);
            }

            for (int i = 0; i < total; i++)
            {
                if (is_leaf(i))
                {
                    remove_leaf(i);
                }
            }
        }
    }

    return 0;
}
