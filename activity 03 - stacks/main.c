/*Faça um programa que implemente uma pilha com alocação dinâmica, para armazenar números inteiros.

O usuário deve poder incluir quantos elementos desejar na pilha.

As opções permitidas para o usuário são:

1 - Empilhar um elemento (inserir na pilha)

2 - Desempilhar um elemento (retirar o elemento do topo da pilha)

3 - Imprimir o conteúdo da pilha*/


#include <stdio.h>
#include <stdlib.h>

#define true 1
#define false 0

struct elemento {
	int dado; 
	struct elemento *prox; 
}; typedef struct elemento *Pilha;

Pilha criaPilhaTop() {
	return NULL;
}

int pilhaVazia(Pilha p) {
	if (p == NULL) {
		return (true);
	} else {
	return (false);
	}
}

Pilha empilha(Pilha plh, int ele) {
	Pilha novoElemento;
	novoElemento = malloc(sizeof(struct elemento)); 
	novoElemento->dado = ele; 
	novoElemento->prox = plh; 
	return(novoElemento); 
}

Pilha desempilha (Pilha pilha, int *ele) {
	Pilha ap;
	if (!pilhaVazia(pilha)){ 
		*ele = pilha->dado;
		ap = pilha;
		pilha = pilha -> prox;
		free(ap);
	} else {
		*ele = -1;
		printf("\nPilha Vazia");
	}
	return (pilha);
}

void imprimePilha(Pilha ph) {
	
	Pilha ap;
	printf("itens da pilha top\n");
	ap = ph;
	while (ap != NULL) {
		printf("%d - ",ap->dado);
		ap = ap->prox;
	}
	printf("\n");
}

int main() {

	Pilha ph;
	ph = criaPilhaTop();
	
	int opcao, valor, removido;

    ph = criaPilhaTop();

    do {
        printf("1)Empilhar elemento\n");
        printf("2)Desempilhar elemento\n");
        printf("3)Imprimir pilha\n");
        printf("0)Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {

            case 1:
                printf("Digite um numero: ");
                scanf("%d", &valor);

                ph = empilha(ph, valor);
                break;

            case 2:
                ph = desempilha(ph, &removido);

                if (removido != -1) {
                    printf("Elemento removido: %d\n", removido);
                }
                break;

            case 3:
                imprimePilha(ph);
                break;

            case 0:
                printf("encerrando\n");
                break;

            default:
                printf("opcao invalida, escolha uma das possiveis\n");
        }

    } while (opcao != 0);
    
    while (!pilhaVazia(ph)) {
        ph = desempilha(ph, &removido);
    }


	
	return 0;
}

