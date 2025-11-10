#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LIMITE 10

// Estrutura que representa um item da mochila
typedef struct {
    char nome[30];
    char tipo[20];
    int quantidade;
    int prioridade; // de 1 a 5
} Item;

// Variavel global para saber se o vetor esta ordenado por nome
int organizadoPorNome = 0;

// Funcoes de manipulacao
void inserirItem(Item mochila[], int *contador) {
    if (*contador >= LIMITE) {
        printf("\nA mochila esta cheia! (%d/%d)\n", *contador, LIMITE);
        return;
    }

    printf("\nDigite o nome do item: ");
    scanf("%s", mochila[*contador].nome);
    printf("Digite o tipo do item (arma, cura, municao, etc): ");
    scanf("%s", mochila[*contador].tipo);
    printf("Digite a quantidade: ");
    scanf("%d", &mochila[*contador].quantidade);
    printf("Defina a prioridade (1 a 5): ");
    scanf("%d", &mochila[*contador].prioridade);

    (*contador)++;
    organizadoPorNome = 0; // desorganiza apos nova insercao
    printf("\nItem adicionado com sucesso!\n");
}

void removerItem(Item mochila[], int *contador) {
    if (*contador == 0) {
        printf("\nA mochila esta vazia!\n");
        return;
    }

    char nome[30];
    printf("\nDigite o nome do item a ser removido: ");
    scanf("%s", nome);

    int encontrado = 0;
    for (int i = 0; i < *contador; i++) {
        if (strcmp(mochila[i].nome, nome) == 0) {
            for (int j = i; j < *contador - 1; j++) {
                mochila[j] = mochila[j + 1];
            }
            (*contador)--;
            encontrado = 1;
            organizadoPorNome = 0; // apos remocao, perde organizacao
            printf("\nItem removido com sucesso!\n");
            break;
        }
    }

    if (!encontrado)
        printf("\nItem nao encontrado!\n");
}

void listarItens(Item mochila[], int contador) {
    printf("\n--- Mochila (%d/%d Itens) ---\n", contador, LIMITE);

    if (contador == 0) {
        printf("A mochila esta vazia.\n");
        return;
    }

    for (int i = 0; i < contador; i++) {
        printf("%d. %s | Tipo: %s | Quantidade: %d | Prioridade: %d\n",
               i + 1, mochila[i].nome, mochila[i].tipo,
               mochila[i].quantidade, mochila[i].prioridade);
    }
}

void buscarSequencial(Item mochila[], int contador) {
    if (contador == 0) {
        printf("\nA mochila esta vazia!\n");
        return;
    }

    char nome[30];
    printf("\nDigite o nome do item que deseja buscar: ");
    scanf("%s", nome);

    int comparacoes = 0;
    int encontrado = 0;

    for (int i = 0; i < contador; i++) {
        comparacoes++;
        if (strcmp(mochila[i].nome, nome) == 0) {
            printf("\nItem encontrado!\n");
            printf("Nome: %s | Tipo: %s | Quantidade: %d | Prioridade: %d\n",
                   mochila[i].nome, mochila[i].tipo,
                   mochila[i].quantidade, mochila[i].prioridade);
            encontrado = 1;
            break;
        }
    }

    if (!encontrado)
        printf("\nItem nao encontrado!\n");

    printf("Comparacoes realizadas: %d\n", comparacoes);
}

// Funcoes de ordenacao
void ordenarPorNome(Item mochila[], int contador) {
    Item temp;
    for (int i = 0; i < contador - 1; i++) {
        for (int j = 0; j < contador - i - 1; j++) {
            if (strcmp(mochila[j].nome, mochila[j + 1].nome) > 0) {
                temp = mochila[j];
                mochila[j] = mochila[j + 1];
                mochila[j + 1] = temp;
            }
        }
    }
    organizadoPorNome = 1;
    printf("\nMochila organizada por nome!\n");
}

void ordenarPorTipo(Item mochila[], int contador) {
    Item temp;
    for (int i = 0; i < contador - 1; i++) {
        for (int j = 0; j < contador - i - 1; j++) {
            if (strcmp(mochila[j].tipo, mochila[j + 1].tipo) > 0) {
                temp = mochila[j];
                mochila[j] = mochila[j + 1];
                mochila[j + 1] = temp;
            }
        }
    }
    organizadoPorNome = 0;
    printf("\nMochila organizada por tipo!\n");
}

void ordenarPorPrioridade(Item mochila[], int contador) {
    Item temp;
    for (int i = 0; i < contador - 1; i++) {
        for (int j = 0; j < contador - i - 1; j++) {
            if (mochila[j].prioridade > mochila[j + 1].prioridade) {
                temp = mochila[j];
                mochila[j] = mochila[j + 1];
                mochila[j + 1] = temp;
            }
        }
    }
    organizadoPorNome = 0;
    printf("\nMochila organizada por prioridade!\n");
}

// Busca binaria
void buscaBinariaPorNome(Item mochila[], int contador) {
    if (!organizadoPorNome) {
        printf("\nA mochila nao esta organizada por nome!\n");
        printf("Organize por nome antes de usar a busca binaria.\n");
        return;
    }

    char nome[30];
    printf("\nDigite o nome do item para busca binaria: ");
    scanf("%s", nome);

    int inicio = 0, fim = contador - 1, comparacoes = 0;
    int encontrado = 0;

    while (inicio <= fim) {
        int meio = (inicio + fim) / 2;
        comparacoes++;
        int cmp = strcmp(nome, mochila[meio].nome);

        if (cmp == 0) {
            printf("\nItem encontrado!\n");
            printf("Nome: %s | Tipo: %s | Quantidade: %d | Prioridade: %d\n",
                   mochila[meio].nome, mochila[meio].tipo,
                   mochila[meio].quantidade, mochila[meio].prioridade);
            encontrado = 1;
            break;
        } else if (cmp < 0) {
            fim = meio - 1;
        } else {
            inicio = meio + 1;
        }
    }

    if (!encontrado)
        printf("\nItem nao encontrado!\n");

    printf("Comparacoes realizadas: %d\n", comparacoes);
}

// Submenu de organizacao
void menuOrganizar(Item mochila[], int contador) {
    int opcao;
    do {
        printf("\n--- MENU DE ORGANIZACAO ---\n");
        printf("1. Organizar por nome\n");
        printf("2. Organizar por tipo\n");
        printf("3. Organizar por prioridade\n");
        printf("0. Retornar\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                ordenarPorNome(mochila, contador);
                break;
            case 2:
                ordenarPorTipo(mochila, contador);
                break;
            case 3:
                ordenarPorPrioridade(mochila, contador);
                break;
            case 0:
                printf("\nRetornando ao menu principal...\n");
                break;
            default:
                printf("\nOpcao invalida!\n");
        }
    } while (opcao != 0);
}

int main() {
    Item mochila[LIMITE];
    int contador = 0;
    int opcao;

    do {
        printf("\n===== MENU PRINCIPAL =====\n");
        printf("Itens na mochila: %d/%d\n", contador, LIMITE);
        printf("1. Adicionar item\n");
        printf("2. Remover item\n");
        printf("3. Listar itens\n");
        printf("4. Buscar sequencial\n");
        printf("5. Organizar mochila\n");
        printf("6. Busca binaria por nome\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                inserirItem(mochila, &contador);
                listarItens(mochila, contador);
                break;
            case 2:
                removerItem(mochila, &contador);
                listarItens(mochila, contador);
                break;
            case 3:
                listarItens(mochila, contador);
                break;
            case 4:
                buscarSequencial(mochila, contador);
                break;
            case 5:
                menuOrganizar(mochila, contador);
                break;
            case 6:
                buscaBinariaPorNome(mochila, contador);
                break;
            case 0:
                printf("\nSaindo...\n");
                break;
            default:
                printf("\nOpcao invalida!\n");
        }
    } while (opcao != 0);

    return 0;
}
