/*Implemente um programa que permite ao usuário:

1. Informar 10 números inteiros. O programa deve armazenar esses números em um vetor;

2. Informar um número a ser buscado no vetor, utilizando a busca sequencial, imprimindo na tela a posição do elemento, caso encontrado, ou a mensagem "Valor não encontrado".

3. Informar um número a ser buscado no vetor, utilizando a busca binária, imprimindo na tela a posição do elemento, caso encontrado, ou a mensagem "Valor não encontrado". 
Para realizar essa busca, o usuário deve ter fornecido os valores em ordem crescente.*/

#include <stdio.h>

int buscarSequencialmente(int *vetorPercorrer, int tamanhoLegal, int valorTop) {
    int i = 0;
    int posicaoAtual = -1;
    while ((i < tamanhoLegal) && (posicaoAtual == -1)) {
        if (valorTop == vetorPercorrer[i]) {
            posicaoAtual = i;
        }
        i++;
    }
    return (posicaoAtual);
}

int buscarBinariamente(int *vetorPercorrer, int inicioDoVetor, int fimDoVetor, int valorTop) {
    int meioDoVetor;
    int posicaoBacana = -1;
    int inicioTop, fimFera;

    inicioTop = inicioDoVetor;
    fimFera = fimDoVetor;

    while ((inicioTop <= fimFera) && (posicaoBacana == -1)) {
        meioDoVetor = (inicioTop + fimFera) / 2;

        if (valorTop == vetorPercorrer[meioDoVetor]) {
            posicaoBacana = meioDoVetor;
        } else if (valorTop > vetorPercorrer[meioDoVetor]) {
            inicioTop = meioDoVetor + 1;
        } else {
            fimFera = meioDoVetor - 1;
        }
    }   
    return posicaoBacana;
}

int main (){

    int vetorTop[10];

    for (int i = 0; i < 10; i++) {
        printf("Digite o %d numero em ordem crescente: ", i + 1);
        scanf("%d", &vetorTop[i]);
    }

    int opcao;

    do {
        printf("1 - Busca sequencial\n");
        printf("2 - Busca binaria\n");
        printf("3 - Sair do programa\n");
        printf("Escolha uma das opcoes: ");

        scanf("%d", &opcao);

        int valorBuscado;
        int posicao;

        switch (opcao) {
        case 1:
            printf("Digite o valor que deseja buscar: ");
            scanf("%d", &valorBuscado);
            posicao = buscarSequencialmente(vetorTop, 10, valorBuscado);
            if (posicao != -1) {
                printf("Valor encontrado na posicao %d\n", posicao + 1);
            }else {
                printf("Valor nao encontrado\n");
            }
        break;

        case 2:
            printf("Digite o valor que deseja buscar: ");
            scanf("%d", &valorBuscado);
            posicao = buscarBinariamente(vetorTop, 0, 9, valorBuscado);
            if (posicao != -1) {
                printf("Valor encontrado na posicao %d\n", posicao + 1);
            }else {
                printf("Valor nao encontrado\n");
            }
        break;

        case 3:
            printf("Saindo do programa\n");
        break;

        default:
            printf("Opcao invalida\n");
        break;
        }


    } while (opcao != 3);

        return 0;
    }
