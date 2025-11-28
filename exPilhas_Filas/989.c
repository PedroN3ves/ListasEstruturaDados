#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <limits.h>

typedef struct _deque deque_t;
typedef struct _node node_t;

// Guarda um ponteiro pro node anterior, para o proximo node e o valor guardado
struct _node
{
    node_t *prev;
    node_t *next;
    int value;
};

// Guarda um ponteiro para o primeiro node, um ponteiro para o ultimo node, e o tamanho do deque
struct _deque
{
    node_t *front;
    node_t *rear;
    int size;
};

// Cria um node que guarda os valores que são enfileirados no deque
node_t *node_new(int value)
{
    node_t *new_node = (node_t *)malloc(sizeof(node_t));
    new_node->value = value;
    new_node->prev = NULL;
    new_node->next = NULL;
    return new_node;
}

// Cria um deque dinamicamente e retorna seu endereço de memoria
deque_t *construct()
{
    deque_t *new_deque = (deque_t *)malloc(sizeof(deque_t));
    new_deque->front = NULL;
    new_deque->rear = NULL;
    new_deque->size = 0;
    return new_deque;
}
// Libera a memória do conteúdo e do próprio deque
void destruct(deque_t *deque)
{
    node_t *current = deque->front;
    while (current != NULL)
    {
        node_t *aux = current;
        current = current->next;
        free(aux);
    }

    free(deque);
}

// Retorna o tamanho do deque
int size(deque_t *deque)
{
    if (deque == NULL)
    {
        return 0;
    }
    return deque->size;
}
// Retorna verdadeiro se o deque esta vazio, caso contrário, retorna falso
bool empty(deque_t *deque)
{
    if (deque == NULL)
    {
        return true;
    }
    return deque->size == 0;
}

// Retorna o valor da frente da lista, retorna int_min quando a lista estiver vazia
int front(deque_t *deque)
{
    if (deque->front == NULL)
    {
        return -1;
    }
    return deque->front->value;
}
// Retorna o valor do fim da lista, retorna int_min quando a lista estiver vazia
int rear(deque_t *deque)
{
    if (deque->rear == NULL)
    {
        return -1;
    }
    return deque->rear->value;
}

// Cria um nó que guarda um valor e o adiciona ao fim do deque
void enqueue_rear(deque_t *deque, int value)
{
    node_t *new_node = node_new(value);
    if (empty(deque))
    {
        deque->front = new_node;
        deque->rear = new_node;
    }
    else
    {
        new_node->prev = deque->rear;
        deque->rear->next = new_node;
        deque->rear = new_node;
    }

    deque->size++;
}
// Cria um nó que guarda um valor e o adiciona ao inicio do deque
void enqueue_front(deque_t *deque, int value)
{
    node_t *new_node = node_new(value);
    if (empty(deque))
    {
        deque->front = new_node;
        deque->rear = new_node;
    }
    else
    {
        new_node->next = deque->front;
        deque->front->prev = new_node;
        deque->front = new_node;
    }

    deque->size++;
}
// Retira o valor do final caso não esteja vazia
void dequeue_rear(deque_t *deque)
{
    if (empty(deque))
    {
        return;
    }

    node_t *aux = deque->rear;
    if (deque->front == deque->rear)
    {
        deque->front = NULL;
        deque->rear = NULL;
    }
    else
    {
        deque->rear = aux->prev;
        deque->rear->next = NULL;
    }

    free(aux);
    deque->size--;
}
// Retira o valor da frente caso não esteja vazia
void dequeue_front(deque_t *deque)
{
    if (empty(deque))
    {
        return;
    }

    node_t *aux = deque->front;
    if (deque->front == deque->rear)
    {
        deque->front = NULL;
        deque->rear = NULL;
    }
    else
    {
        deque->front = aux->next;
        deque->front->prev = NULL;
    }

    free(aux);
    deque->size--;
}
// Limpa o conteudo do deque(deixa ele vazio)
void erase(deque_t *deque)
{
    node_t *current = deque->front;
    while (current != NULL)
    {
        node_t *aux = current;
        current = current->next;
        free(aux);
    }

    deque->front = NULL;
    deque->rear = NULL;
    deque->size = 0;
}

// Imprime o deque em uma unica linha, com os elementos separados por um espaço,
// terminando com um \n, lembrando de respeitar os conceitos de fila.
void print(deque_t *deque)
{
    node_t *current = deque->front;
    while (current != NULL)
    {
        if (current->next == NULL)
        {
            printf("%d", current->value);
        }
        else
        {
            printf("%d ", current->value);
        }
        current = current->next;
    }
    printf("\n");
}

int main()
{
    int i, num;
    scanf("%d", &num);

    deque_t *deque = construct();

    int vector[num];
    for (i = 0; i < num; ++i)
        scanf("%d", &vector[i]);

    for (i = 0; i < num; ++i)
        enqueue_rear(deque, vector[i]);

    printf("%d\n", front(deque));
    printf("%d\n", rear(deque));

    if (!empty(deque))
        printf("The size of the deque %d\n", size(deque));
    else
        printf("The deque is empty\n");

    scanf("%d", &num);
    for (i = 0; i < num; ++i)
        enqueue_front(deque, i);
    print(deque);
    dequeue_front(deque);
    print(deque);
    dequeue_rear(deque);
    print(deque);

    erase(deque);
    for (i = 0; i < 3; ++i)
        enqueue_rear(deque, i);

    print(deque);
    destruct(deque);

    return 0;
}

// Insira o código aqui