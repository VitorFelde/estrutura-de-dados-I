/*Faça um programa que implemente uma árvore binária com alocação dinâmica, para armazenar números inteiros.

O usuário deve poder incluir quantos elementos desejar na árvore.

As opções permitidas para o usuário são:

1 - Inserir um elemento na árvore

2 - Retirar um elemento da árvore

3 - Buscar um elemento na árvore, indicando como saída se o elemento existe ou não na árvore

4 - Imprimir todos os elementos da árvore em pré-ordem

5 - Imprimir todos os elementos da árvore em ordem crescente

6 - Imprimir todos os elementos da árvore em pós-ordem

Deve ser postado o código fonte em C, compilável e funcionando, sem o uso de bibliotecas específicas de Windows.*/

#include <stdio.h>
#include <stdlib.h>

struct Elemento {
    int dado;
    struct Elemento *esq;
    struct Elemento *dir;
};

typedef struct Elemento *Arvore;

Arvore criaArvore() {
    return NULL;
}

void insereArvore(Arvore *a, int valor) {
    if ((*a) == NULL) {
        (*a) = (Arvore)malloc(sizeof(struct Elemento));

        (*a)->dado = valor;
        (*a)->esq = NULL;
        (*a)->dir = NULL;
    } else if (valor < (*a)->dado) {
        insereArvore(&((*a)->esq), valor);
    } else if (valor > (*a)->dado) {
        insereArvore(&((*a)->dir), valor);
    } else {
        printf("\nvalor ja esta na lista\n");
    }
}

Arvore buscaArvore(Arvore a, int valor) {
    if (a == NULL) {
        return NULL;
    } else if (valor < a->dado) {
        return buscaArvore(a->esq, valor);
    } else if (valor > a->dado) {
        return buscaArvore(a->dir, valor);
    } else {
        return a;
    }
}

void preOrdem(Arvore a) {
    if (a != NULL) {
        printf("\n%d", a->dado);
        preOrdem(a->esq);
        preOrdem(a->dir);
    }
}

void inOrdemAsc(Arvore a) {
    if (a != NULL) {
        inOrdemAsc(a->esq);
        printf("\n%d", a->dado);
        inOrdemAsc(a->dir);
    }
}

void posOrdem(Arvore a) {
    if (a != NULL) {
        posOrdem(a->esq);
        posOrdem(a->dir);
        printf("\n%d", a->dado);
    }
}

void antecessor(Arvore a, Arvore *x) {
    Arvore aux;

    if ((*x)->dir != NULL) {
        antecessor(a, &((*x)->dir));
    } else {
        a->dado = (*x)->dado;

        aux = *x;
        *x = aux->esq;

        free(aux);
    }
}

void retiraArvore(Arvore *a, int valor) {
    Arvore aux;

    if (*a != NULL) {
        if (valor > ((*a)->dado)) {
            retiraArvore(&((*a)->dir), valor);
        }
        else if (valor < ((*a)->dado)) {
            retiraArvore(&((*a)->esq), valor);
        }
        else {
            if ((*a)->dir == NULL) {
                aux = (*a);
                *a = aux->esq;
                free(aux);
            }
            else if ((*a)->esq == NULL) {
                aux = (*a)->dir;
                free(*a);
                *a = aux;
            }
            else {
                antecessor(*a, &((*a)->esq));
            }
        }
    }
}

int main() {
    Arvore a;
    int opcao, valor;

    a = criaArvore();

    do {
        printf("\n1 - Inserir um elemento na árvore\n");
        printf("2 - Retirar um elemento da árvore\n");
        printf("3 - Buscar um elemento na árvore\n");
        printf("4 - Imprimir todos os elementos da árvore em pré-ordem\n");
        printf("5 - Imprimir todos os elementos da árvore em ordem crescente\n");
        printf("6 - Imprimir todos os elementos da árvore em pós-ordem\n");
        printf("7 - sair do programa topzao\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                printf("Digite o valor: ");
                scanf("%d", &valor);
                insereArvore(&a, valor);
            break;

            case 2:
                printf("Digite o valor que deseja retirar ");
                scanf("%d", &valor);
                retiraArvore(&a, valor);
            break;

            case 3:
                printf("Digite o valor que deseja buscar: ");
                scanf("%d", &valor);

                if (buscaArvore(a, valor) != NULL) {
                    printf("\nElemento existe na arvore.\n");
                }
                else {
                    printf("\nElemento nao existe na arvore\n");
                }
            break;

            case 4:
                printf("\nElementos em pre-ordem\n");
                preOrdem(a);
            break;

            case 5:
                printf("\nElementos em ordem crescente\n");
                inOrdemAsc(a);
            break;

            case 6:
                printf("\nElementos em pos-ordem\n");
                posOrdem(a);
            break;

            case 7:
                printf("\nSaindo do programa top\n");
            break;
        }

    } while (opcao != 7);

    return 0;
}
