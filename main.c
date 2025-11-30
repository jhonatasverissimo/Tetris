#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FILA 5   // Tamanho da fila de pecas

// ------------------ STRUCT DA PECA ------------------
typedef struct {
    char nome;   // Tipo da peca: 'I', 'O', 'T', 'L'
    int id;      // Identificador unico
} Peca;


// ------------------ VARIAVEIS GLOBAIS ------------------
Peca fila[MAX_FILA];
int inicio = 0;
int fim = 0;
int qtd = 0;
int contadorID = 0;


// ------------------ GERAR PECA ------------------
Peca gerarPeca() {
    char tipos[] = {'I', 'O', 'T', 'L'};
    Peca nova;
    nova.nome = tipos[rand() % 4];
    nova.id = contadorID++;
    return nova;
}


// ------------------ ENQUEUE ------------------
void enqueue(int mostrarMensagem) {
    if (qtd == MAX_FILA) {
        printf("\nX A fila esta cheia! Nao e possivel adicionar mais pecas.\n");
        return;
    }

    fila[fim] = gerarPeca();
    fim = (fim + 1) % MAX_FILA;
    qtd++;

    // So mostra mensagem quando for o usuario que adiciona
    if (mostrarMensagem) {
        printf("\nPeca adicionada: [%c %d]\n", fila[(fim - 1 + MAX_FILA) % MAX_FILA].nome,
                                             fila[(fim - 1 + MAX_FILA) % MAX_FILA].id);
    }
}


// ------------------ DEQUEUE ------------------
void dequeue() {
    if (qtd == 0) {
        printf("\nX Nao ha pecas para jogar! Fila vazia.\n");
        return;
    }

    Peca removida = fila[inicio];
    inicio = (inicio + 1) % MAX_FILA;
    qtd--;

    printf("\nPeca jogada: [%c %d]\n", removida.nome, removida.id);
}


// ------------------ EXIBIR FILA ------------------
void exibirFila() {
    printf("\n===== Fila de Pecas =====\n");

    if (qtd == 0) {
        printf("(fila vazia)\n");
        return;
    }

    int idx = inicio;
    for (int i = 0; i < qtd; i++) {
        printf("[%c %d] ", fila[idx].nome, fila[idx].id);
        idx = (idx + 1) % MAX_FILA;
    }

    printf("\n=========================\n");
}


// ------------------ MAIN ------------------
int main() {
    srand(time(NULL));

    // Inicializa a fila com 5 pecas SEM mostrar mensagem
    for (int i = 0; i < MAX_FILA; i++) {
        enqueue(0);   // 0 = nao mostrar mensagem
    }

    int opcao;

    do {
        exibirFila();

        printf("\nOpcoes:\n");
        printf("1 - Jogar peca\n");
        printf("2 - Inserir nova peca\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                dequeue();
                break;

            case 2:
                enqueue(1);  // 1 = mostrar mensagem ao adicionar
                break;

            case 0:
                printf("\nEncerrando...\n");
                break;

            default:
                printf("\nX Opcao invalida! Tente novamente.\n");
        }

    } while (opcao != 0);

    return 0;
}
