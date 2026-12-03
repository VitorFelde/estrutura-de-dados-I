#include <stdio.h>
#include <stdlib.h>

#define TAM_HASH 11

typedef struct no
{
    int info;
    struct no *prox;
} No;

typedef No *Lista;

Lista criaLista()
{
    return NULL;
}

Lista inserirLista(Lista l, int valor)
{
    Lista novo = (Lista)malloc(sizeof(No));
    if (novo == NULL)
    {
        printf("nao foi possivel alocar na memoria\n");
        return l;
    }
    novo -> info = valor;
    novo ->prox = l;
    return novo;
}

Lista retiraLista(Lista l, int valor) {
    Lista ant = NULL;
    Lista p = l;

    while (p != NULL && p -> info != valor)
    {
        ant = p;
        p = p->prox;
    }

    if (p == NULL)
    {
        printf("Elemento nao encontrado para remocao");
        return l;
    }

    if (ant == NULL)
    {
        l = p->prox;
    }
    else
    {
        ant->prox = p->prox;
    }

    free(p);
    printf("Removido\n");
    return l;
}

int buscaLista(Lista l, int valor)
{
    Lista p = l;
    while (p != NULL)
    {
        if (p->info == valor)
        {
            return 1;
        }
        p = p->prox;
    }
    return 0;
}

void imprimirLista(Lista l)
{
    Lista p = l;
    while (p != NULL)
    {
        printf("%d -> ", p->info);
        p = p->prox;
    }
    printf("nul");
}

void liberarLista(Lista l)
{
    Lista p = l;
    while (p != NULL)
    {
        Lista temp = p->prox;
        free(p);
        p = temp;
    }
}

int hashTop(int chave)
{
    return ((chave % TAM_HASH) + TAM_HASH) % TAM_HASH;
}

void criarHash(Lista *h)
{
    for (int i = 0; i < TAM_HASH; i++)
    {
        h[i] = criaLista();
    }
}

void inserirHash(Lista *h, int valor)
{
    int i = hashTop(valor);
    h[i] = inserirLista(h[i], valor);
}

void removerHash(Lista *h, int valor)
{
    int i = hashTop(valor);
    h[i] = retiraLista(h[i], valor);
}

int buscarHash(Lista *h, int valor)
{
    int i = hashTop(valor);
    return buscaLista(h[i], valor);
}

void imprimirHash(Lista *h)
{
    for (int i = 0; i < TAM_HASH; i++)
    {
        printf("\nhash[%d]: ", i);
        imprimirLista(h[i]);
        printf ("\n");
    }
}

void liberarHash(Lista *h)
{
    for (int i = 0; i < TAM_HASH; i++)
    {
        liberarLista(h[i]);
    }
}

int main()
{
    Lista hash[TAM_HASH];
    int opcao, valor;

    criarHash(hash);

    do
    {
        printf("1 Inserir um elemento no hash\n");
        printf("2 Retirar um elemento do hash\n");
        printf("3 Buscar um elemento no hash\n");
        printf("4 Imprimir todos os elementos do hash\n");
        printf("0 Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao)
        {
        case 1:
            printf("Digite o numero inteiro para inserir: ");
            scanf("%d", &valor);
            inserirHash(hash, valor);
            printf("Elemento inserido \n");
            break;

        case 2:
            printf("Digite o numero inteiro para retirar: ");
            scanf("%d", &valor);
            removerHash(hash, valor);
            break;

        case 3:
            printf("Digite o numero inteiro para buscar: ");
            scanf("%d", &valor);
            if (buscarHash(hash, valor))
            {
                printf("o elemento %d esta no hash - %d\n", valor, hashTop(valor));
            }
            else
            {
                printf("o elemento %d nao esta no hash\n", valor);
            }
            break;

        case 4:
            imprimirHash(hash);
            break;

        case 0:
            liberarHash(hash);
            printf("Encerrando programa\n");
            break;

        default:
            printf("Opcao invalida");
        }

    } while (opcao != 0);

    return 0;
}
