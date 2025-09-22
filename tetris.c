#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FILA 5
#define MAX_PILHA 3

// ---------- Estruturas ----------
typedef struct {
    char nome; // Tipo da peça: 'I', 'O', 'T', 'L'
    int id;    // Identificador único
} Peca;

typedef struct {
    Peca elementos[MAX_FILA];
    int frente, tras, tamanho;
} Fila;

typedef struct {
    Peca elementos[MAX_PILHA];
    int topo;
} Pilha;

// ---------- Variável Global ----------
int contadorID = 0;

// ---------- Funções Utilitárias ----------
Peca gerarPeca() {
    char tipos[] = {'I', 'O', 'T', 'L'};
    Peca nova;
    nova.nome = tipos[rand() % 4];
    nova.id = contadorID++;
    return nova;
}

// ---------- Fila Circular ----------
void inicializarFila(Fila *fila) {
    fila->frente = 0;
    fila->tras = -1;
    fila->tamanho = 0;
}

int filaCheia(Fila *fila) { return fila->tamanho == MAX_FILA; }
int filaVazia(Fila *fila) { return fila->tamanho == 0; }

void enfileirar(Fila *fila, Peca peca) {
    if (filaCheia(fila)) return;
    fila->tras = (fila->tras + 1) % MAX_FILA;
    fila->elementos[fila->tras] = peca;
    fila->tamanho++;
}

Peca desenfileirar(Fila *fila) {
    Peca removida = {'-', -1};
    if (filaVazia(fila)) return removida;
    removida = fila->elementos[fila->frente];
    fila->frente = (fila->frente + 1) % MAX_FILA;
    fila->tamanho--;
    return removida;
}

// ---------- Pilha ----------
void inicializarPilha(Pilha *pilha) { pilha->topo = -1; }
int pilhaCheia(Pilha *pilha) { return pilha->topo == MAX_PILHA - 1; }
int pilhaVazia(Pilha *pilha) { return pilha->topo == -1; }

void empilhar(Pilha *pilha, Peca peca) {
    if (!pilhaCheia(pilha))
        pilha->elementos[++pilha->topo] = peca;
}

Peca desempilhar(Pilha *pilha) {
    Peca removida = {'-', -1};
    if (pilhaVazia(pilha)) return removida;
    return pilha->elementos[pilha->topo--];
}

// ---------- Exibição ----------
void mostrarFila(Fila *fila) {
    printf("Fila de pecas: ");
    if (filaVazia(fila)) {
        printf("[Vazia]");
    } else {
        for (int i = 0; i < fila->tamanho; i++) {
            int index = (fila->frente + i) % MAX_FILA;
            printf("[%c %d] ", fila->elementos[index].nome, fila->elementos[index].id);
        }
    }
    printf("\n");
}

void mostrarPilha(Pilha *pilha) {
    printf("Pilha de reserva (Topo -> Base): ");
    if (pilhaVazia(pilha)) {
        printf("[Vazia]");
    } else {
        for (int i = pilha->topo; i >= 0; i--) {
            printf("[%c %d] ", pilha->elementos[i].nome, pilha->elementos[i].id);
        }
    }
    printf("\n");
}

// ---------- Ações ----------
void jogarPeca(Fila *fila) {
    Peca jogada = desenfileirar(fila);
    if (jogada.id != -1)
        printf("Jogou a peca [%c %d]\n", jogada.nome, jogada.id);
    enfileirar(fila, gerarPeca()); // Mantém a fila cheia
}

void reservarPeca(Fila *fila, Pilha *pilha) {
    if (pilhaCheia(pilha)) {
        printf("Pilha cheia! Nao pode reservar mais.\n");
        return;
    }
    Peca reservada = desenfileirar(fila);
    if (reservada.id != -1) {
        empilhar(pilha, reservada);
        printf("Reservou a peca [%c %d]\n", reservada.nome, reservada.id);
        enfileirar(fila, gerarPeca()); // Mantém a fila cheia
    }
}

void usarReservada(Pilha *pilha) {
    Peca usada = desempilhar(pilha);
    if (usada.id != -1)
        printf("Usou a peca reservada [%c %d]\n", usada.nome, usada.id);
}

void trocarAtual(Fila *fila, Pilha *pilha) {
    if (filaVazia(fila) || pilhaVazia(pilha)) {
        printf("Nao ha pecas suficientes para troca.\n");
        return;
    }
    int frente = fila->frente;
    Peca temp = fila->elementos[frente];
    fila->elementos[frente] = pilha->elementos[pilha->topo];
    pilha->elementos[pilha->topo] = temp;
    printf("Troca realizada entre frente da fila e topo da pilha.\n");
}

void trocaMultipla(Fila *fila, Pilha *pilha) {
    if (fila->tamanho < 3 || pilha->topo < 2) {
        printf("Nao ha pecas suficientes para troca multipla.\n");
        return;
    }
    for (int i = 0; i < 3; i++) {
        int index = (fila->frente + i) % MAX_FILA;
        Peca temp = fila->elementos[index];
        fila->elementos[index] = pilha->elementos[pilha->topo - i];
        pilha->elementos[pilha->topo - i] = temp;
    }
    printf("Troca multipla realizada entre 3 pecas da fila e 3 da pilha.\n");
}

// ---------- Programa Principal ----------
int main() {
    srand(time(NULL));
    Fila fila;
    Pilha pilha;
    inicializarFila(&fila);
    inicializarPilha(&pilha);

    // Inicializa a fila com 5 peças
    for (int i = 0; i < MAX_FILA; i++)
        enfileirar(&fila, gerarPeca());

    int opcao;
    do {
        printf("\n=== ESTADO ATUAL ===\n");
        mostrarFila(&fila);
        mostrarPilha(&pilha);

        printf("\nOpcoes:\n");
        printf("1 - Jogar peca da frente da fila\n");
        printf("2 - Enviar peca da fila para a pilha de reserva\n");
        printf("3 - Usar peca da pilha de reserva\n");
        printf("4 - Trocar frente da fila com topo da pilha\n");
        printf("5 - Trocar 3 primeiras da fila com 3 da pilha\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: jogarPeca(&fila); break;
            case 2: reservarPeca(&fila, &pilha); break;
            case 3: usarReservada(&pilha); break;
            case 4: trocarAtual(&fila, &pilha); break;
            case 5: trocaMultipla(&fila, &pilha); break;
            case 0: printf("Encerrando o programa...\n"); break;
            default: printf("Opcao invalida!\n");
        }
    } while (opcao != 0);

    return 0;
}
