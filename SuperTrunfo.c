#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CARTAS 20
#define ATRIBUTOS 3

typedef struct {
    char nome[50];
    int atributos[ATRIBUTOS];
} Carta;

void inicializarCartas(Carta cartas[], int *n) {
    // Exemplo simples: você pode aumentar até MAX_CARTAS
    *n = 5;
    strcpy(cartas[0].nome, "CartaA");
    cartas[0].atributos[0] = 80; // por exemplo velocidade
    cartas[0].atributos[1] = 70; // força
    cartas[0].atributos[2] = 90; // resistência

    strcpy(cartas[1].nome, "CartaB");
    cartas[1].atributos[0] = 60;
    cartas[1].atributos[1] = 85;
    cartas[1].atributos[2] = 75;

    strcpy(cartas[2].nome, "CartaC");
    cartas[2].atributos[0] = 90;
    cartas[2].atributos[1] = 80;
    cartas[2].atributos[2] = 60;

    strcpy(cartas[3].nome, "CartaD");
    cartas[3].atributos[0] = 50;
    cartas[3].atributos[1] = 65;
    cartas[3].atributos[2] = 95;

    strcpy(cartas[4].nome, "CartaE");
    cartas[4].atributos[0] = 88;
    cartas[4].atributos[1] = 92;
    cartas[4].atributos[2] = 68;
}

int escolherCarta(int total) {
    int escolha = rand() % total;
    return escolha;
}

int compararAtributo(Carta *c1, Carta *c2, int atributo) {
    if (c1->atributos[atributo] > c2->atributos[atributo]) return 1;
    else if (c1->atributos[atributo] < c2->atributos[atributo]) return -1;
    else return 0;
}

void imprimirCarta(Carta *c) {
    printf("%s: [Vel=%d, For=%d, Res=%d]\n", c->nome,
           c->atributos[0], c->atributos[1], c->atributos[2]);
}

int main() {
    srand((unsigned)time(NULL));
    Carta cartas[MAX_CARTAS];
    int nCartas;
    inicializarCartas(cartas, &nCartas);

    // Jogador vs Computador simples
    int pontuacaoJogador = 0;
    int pontuacaoPC = 0;

    printf("Início do jogo Super Trunfo (versão simples)\n");

    for (int rodada = 0; rodada < nCartas; rodada++) {
        printf("\nRodada %d\n", rodada+1);

        int idxJogador = escolherCarta(nCartas);
        int idxPC = escolherCarta(nCartas);

        // evita escolher a mesma carta
        while (idxPC == idxJogador) {
            idxPC = escolherCarta(nCartas);
        }

        printf("Sua carta: ");
        imprimirCarta(&cartas[idxJogador]);
        printf("Carta do PC: ");
        imprimirCarta(&cartas[idxPC]);

        int atributoEscolhido;
        printf("Escolha atributo: 0-Velocidade, 1-Força, 2-Resistência: ");
        scanf("%d", &atributoEscolhido);
        if (atributoEscolhido < 0 || atributoEscolhido >= ATRIBUTOS) {
            printf("Atributo inválido. Pulei para 0.\n");
            atributoEscolhido = 0;
        }

        int resultado = compararAtributo(&cartas[idxJogador], &cartas[idxPC], atributoEscolhido);
        if (resultado > 0) {
            printf("Você venceu a rodada!\n");
            pontuacaoJogador++;
        } else if (resultado < 0) {
            printf("Você perdeu a rodada.\n");
            pontuacaoPC++;
        } else {
            printf("Empate.\n");
        }
    }

    printf("\n=== Resultado Final ===\n");
    printf("Você: %d   PC: %d\n", pontuacaoJogador, pontuacaoPC);
    if (pontuacaoJogador > pontuacaoPC) {
        printf("Parabéns, você venceu o jogo!\n");
    } else if (pontuacaoJogador < pontuacaoPC) {
        printf("O PC venceu. Tente de novo.\n");
    } else {
        printf("Empate no jogo!\n");
    }

    return 0;
}
