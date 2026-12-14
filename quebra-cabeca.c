#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define TAMANHO_VETOR 16

void preencherVetor(int vetor[]) {
    for (int i = 0; i < TAMANHO_VETOR; i++) {
        vetor[i] = i;
    }
}

int encontrarNumero(int vetor[], int numero) {
    for (int i = 0; i < TAMANHO_VETOR; i++) {
        if (vetor[i] == numero) {
            return i;
        }
    }
    
    return -1;
}

bool estaEmOrdem(int vetor[]) {
    for (int i = 0; i < TAMANHO_VETOR; i++) {
        if (vetor[i] != i) {
            return false;
        }
    }
    
    return true;
}

void moveDireita(int vetor[]) {
    int posicao = encontrarNumero(vetor, 15);

    if (posicao % 4 == 0) {
        return;
    }
    
    int tmp = vetor[posicao - 1];
    vetor[posicao - 1] = vetor[posicao];
    vetor[posicao] = tmp;
}

void moveEsquerda(int vetor[]) {
    int posicao = encontrarNumero(vetor, 15);

    if (posicao % 4 == 3) {
        return;
    }
        
    int tmp = vetor[posicao + 1];
    vetor[posicao + 1] = vetor[posicao];
    vetor[posicao] = tmp;
}

void moveBaixo(int vetor[]) {
    int posicao = encontrarNumero(vetor, 15);

    if (posicao < 4) {
        return;
    }
    
    int tmp = vetor[posicao - 4];
    vetor[posicao - 4] = vetor[posicao];
    vetor[posicao] = tmp;
}

void moveCima(int vetor[]) {
    int posicao = encontrarNumero(vetor, 15);

    if (posicao > 11) {
        return;
    }
    
    int tmp = vetor[posicao + 4];
    vetor[posicao + 4] = vetor[posicao];
    vetor[posicao] = tmp;
}

void moveAleatorio(int vetor[]) {
    int movimento = rand() % 4;

    switch (movimento) {
    case 0:
        moveEsquerda(vetor);
        break;
    
    case 1:
        moveDireita(vetor);
        break;

    case 2:
        moveCima(vetor);
        break;

    case 3:
        moveBaixo(vetor);
        break;
    }
}

void embaralhaVetor(int vetor[]) {
    int quantidadeMovimentos = rand() % 500 + 100;

    for (int i = 0; i < quantidadeMovimentos; i++) {
        moveAleatorio(vetor);
    }
}

void move(int vetor[], char movimento) {
    if (movimento == 'w' || movimento == 'c' || movimento == 'A') {
        moveCima(vetor);
    } else if (movimento == 'a' || movimento == 'e' || movimento == 'D') {
        moveEsquerda(vetor);
    } else if (movimento == 's' || movimento == 'b' || movimento == 'B') {
        moveBaixo(vetor);
    } else if (movimento == 'd' || movimento == 'C') {
        moveDireita(vetor);
    }
}

void movePosicao(int vetor[], int posicao) {
    int posicaoVazia = encontrarNumero(vetor, 15);

    if (posicao < 0 || posicao >= TAMANHO_VETOR) {
        return;
    }

    if (posicao % 4 != 3 && posicao + 1 == posicaoVazia) {
        moveDireita(vetor);
    } else if (posicao % 4 != 0 && posicao - 1 == posicaoVazia) {
        moveEsquerda(vetor);
    } else if (posicao + 4 == posicaoVazia) {
        moveBaixo(vetor);
    } else if (posicao - 4 == posicaoVazia) {
        moveCima(vetor);
    }
}

void cor_letra(int r, int g, int b) {
    printf("%c[38;2;%d;%d;%dm", 27, r, g, b);
}

void cor_fundo(int r, int g, int b) {
    printf("%c[48;2;%d;%d;%dm", 27, r, g, b);
}

void cor_normal() {
    printf("%c[0m", 27);
}

void cor_tabuleiro() {
    cor_fundo(140, 70, 20);
}

void cor_peca() {
    cor_fundo(200, 200, 170);
    cor_letra(70, 50, 40);
}

void cor_vazio() {
    cor_fundo(0, 0, 0);
}

void pulaLinha() {
    printf("\r\n");
}

void limpaTela() {
    cor_normal();
    printf("%c[2J", 27);
    printf("%c[H", 27);
}

void desenhaBorda() {
    cor_normal();
    printf("%3s", "");
    cor_tabuleiro();
    printf("%32s", "");
    cor_normal();
    pulaLinha();
}

void desenhaPedacoLinha(int vetor[], int linha, bool comPeca) {
    char desenho[] = "ABCDEFGHIJKLMNO ";

    cor_normal();
    printf("%3s", "");
    cor_tabuleiro();
    printf("  ");

    for (int i = 0; i < 4; i++) {
        int valor = vetor[linha * 4 + i];

        if (valor == 15) {
            cor_vazio();
        } else {
            cor_peca();
        }

        printf("   %c   ", comPeca ? desenho[valor] : ' ');
    }

    cor_tabuleiro();
    printf("  ");
    cor_normal();
    pulaLinha();
}

void desenhaLinha(int vetor[], int linha) {
    desenhaPedacoLinha(vetor, linha, false);
    desenhaPedacoLinha(vetor, linha, true);
    desenhaPedacoLinha(vetor, linha, false);
}

void desenhaMatriz(int vetor[]) {
    limpaTela();
    pulaLinha();
    desenhaBorda();

    for (int linha = 0; linha < 4; linha++) {
        desenhaLinha(vetor, linha);
    }

    desenhaBorda();
}

int main() {
    system("stty raw -echo");
    srand(time(0));

    int vetor[TAMANHO_VETOR];
    char movimento = '\0';
    
    preencherVetor(vetor);
    embaralhaVetor(vetor);

    while (!estaEmOrdem(vetor) && movimento != 'Q' && movimento != 'q') {
        desenhaMatriz(vetor);

        printf("Digite um movimento (w/a/s/d, c/e/b, A/B/C/D) ou Q para sair: ");
        pulaLinha();
        scanf("%c", &movimento);

        if (movimento != 'Q' && movimento != 'q') {
            move(vetor, movimento);
        }
    }
    
    desenhaMatriz(vetor);

    system("stty sane");

    if (estaEmOrdem(vetor)) {
        printf("Parabéns! Você resolveu o quebra-cabeça.\n");
    } else {
        printf("Você saiu do jogo. Até mais!\n");
    }

    return 0;
}