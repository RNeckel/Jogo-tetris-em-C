#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_MAX 5 // capacidade máxima da fila e da pilha

// ---------------------------
// Estruturas de Dados
// ---------------------------

typedef struct {
    char nome[20];
} Peca;

typedef struct {
    Peca pecas[TAM_MAX];
    int frente;
    int tras;
    int qtd;
} Fila; // Fila de peças futuras

typedef struct {
    Peca pecas[TAM_MAX];
    int topo;
} Pilha; // Pilha de peças reservadas


// ---------------------------
// Funções de Fila
// ---------------------------

void inicializarFila(Fila *f) {
    f->frente = 0;
    f->tras = -1;
    f->qtd = 0;
}

int filaVazia(Fila *f) {
    return f->qtd == 0;
}

int filaCheia(Fila *f) {
    return f->qtd == TAM_MAX;
}

void enfileirar(Fila *f, Peca p) {
    if (filaCheia(f)) {
        printf("\n⚠️  A fila de peças futuras está cheia!\n");
        return;
    }
    f->tras = (f->tras + 1) % TAM_MAX;
    f->pecas[f->tras] = p;
    f->qtd++;
}

Peca desenfileirar(Fila *f) {
    Peca p = {"NENHUMA"};
    if (filaVazia(f)) {
        printf("\n⚠️  Não há mais peças futuras!\n");
        return p;
    }
    p = f->pecas[f->frente];
    f->frente = (f->frente + 1) % TAM_MAX;
    f->qtd--;
    return p;
}

void mostrarFila(Fila *f) {
    if (filaVazia(f)) {
        printf("\n(Fila vazia)\n");
        return;
    }
    printf("\n🔮 Peças futuras:\n");
    int i, idx;
    for (i = 0; i < f->qtd; i++) {
        idx = (f->frente + i) % TAM_MAX;
        printf("  - %s\n", f->pecas[idx].nome);
    }
}


// ---------------------------
// Funções de Pilha
// ---------------------------

void inicializarPilha(Pilha *p) {
    p->topo = -1;
}

int pilhaVazia(Pilha *p) {
    return p->topo == -1;
}

int pilhaCheia(Pilha *p) {
    return p->topo == TAM_MAX - 1;
}

void empilhar(Pilha *p, Peca pec) {
    if (pilhaCheia(p)) {
        printf("\n⚠️  A pilha de peças reservadas está cheia!\n");
        return;
    }
    p->pecas[++p->topo] = pec;
    printf("\n📦 Peça '%s' reservada com sucesso!\n", pec.nome);
}

Peca desempilhar(Pilha *p) {
    Peca vazio = {"NENHUMA"};
    if (pilhaVazia(p)) {
        printf("\n⚠️  Não há peças reservadas!\n");
        return vazio;
    }
    return p->pecas[p->topo--];
}

void mostrarPilha(Pilha *p) {
    if (pilhaVazia(p)) {
        printf("\n(Pilha vazia)\n");
        return;
    }
    printf("\n📦 Peças reservadas:\n");
    for (int i = p->topo; i >= 0; i--) {
        printf("  - %s\n", p->pecas[i].nome);
    }
}


// ---------------------------
// Função principal
// ---------------------------

int main() {
    Fila filaFuturas;
    Pilha pilhaReservadas;
    Peca atual = {"NENHUMA"};
    int opcao;

    inicializarFila(&filaFuturas);
    inicializarPilha(&pilhaReservadas);

    // Inserindo peças iniciais na fila
    Peca pecasIniciais[] = {{"Quadrado"}, {"Linha"}, {"T"}, {"L"}, {"Z"}};
    for (int i = 0; i < 5; i++)
        enfileirar(&filaFuturas, pecasIniciais[i]);

    do {
        printf("\n==============================");
        printf("\n🎮  TETRIS STACK - MENU");
        printf("\n==============================");
        printf("\n1. Ver peça atual");
        printf("\n2. Pegar próxima peça da fila");
        printf("\n3. Reservar peça atual");
        printf("\n4. Recuperar peça reservada");
        printf("\n5. Mostrar fila de futuras peças");
        printf("\n6. Mostrar pilha de reservadas");
        printf("\n0. Sair");
        printf("\n==============================");
        printf("\nEscolha uma opção: ");
        scanf("%d", &opcao);
        getchar(); // limpar buffer

        switch (opcao) {
            case 1:
                printf("\n🧱 Peça atual: %s\n", atual.nome);
                break;
            case 2:
                if (strcmp(atual.nome, "NENHUMA") != 0)
                    printf("\n⚠️  Você já tem uma peça atual!\n");
                else
                    atual = desenfileirar(&filaFuturas);
                break;
            case 3:
                if (strcmp(atual.nome, "NENHUMA") == 0)
                    printf("\n⚠️  Nenhuma peça atual para reservar!\n");
                else {
                    empilhar(&pilhaReservadas, atual);
                    strcpy(atual.nome, "NENHUMA");
                }
                break;
            case 4:
                if (strcmp(atual.nome, "NENHUMA") != 0)
                    printf("\n⚠️  Você já tem uma peça atual!\n");
                else
                    atual = desempilhar(&pilhaReservadas);
                break;
            case 5:
                mostrarFila(&filaFuturas);
                break;
            case 6:
                mostrarPilha(&pilhaReservadas);
                break;
            case 0:
                printf("\n👋 Saindo do jogo...\n");
                break;
            default:
                printf("\n❌ Opção inválida!\n");
        }

    } while (opcao != 0);

    return 0;
}
