#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    int N, L;
    scanf("%d", &N);

    for (int i = 0; i < N; i++)
    {
        scanf("%d", &L);

        int hash_total = 0;

        for (int j = 0; j < L; j++)
        {
            char input[100];
            scanf("%s", input);

            int tam = strlen(input);

            for (int z = 0; z < tam; z++)
            {
                char caracter = input[z];
                int valor = (caracter - 'A') + j + z;
                hash_total += valor;
            }
        }

        printf("%d\n", hash_total);
    }

    return 0;
}