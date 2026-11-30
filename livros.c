#include <string.h>
#include <stdio.h>

#define MAX_LIVROS 100
#define TAM_STR 100

typedef struct {
    char titulo[TAM_STR];
    char autor[TAM_STR];
} Livro;

void limpar_nova_linha(char *str) {
    str[strcspn(str, "\n")] = '\0';
}

void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void ler_texto(const char *mensagem, char *destino, int tamanho) {
    printf("%s", mensagem);
    if (fgets(destino, tamanho, stdin) != NULL) {
        limpar_nova_linha(destino);
    }
}

void add_livro(Livro livros[], int *total) {
    if (*total >= MAX_LIVROS) {
        printf("Limite de livros atingido!\n");
        return;
    }

    ler_texto("Título: ", livros[*total].titulo, TAM_STR);
    ler_texto("Autor: ", livros[*total].autor, TAM_STR);

    (*total)++;
    printf("Livro cadastrado com sucesso!\n");
}

void get_livros(const Livro livros[], int total) {
    if (total == 0) {
        printf("Nenhum livro adicionado ainda.\n");
        return;
    }
    
    printf("\n--- Livros ---\n");
    for (int i = 0; i < total; i++) {
        printf("%d. %s — %s\n", i + 1, livros[i].titulo, livros[i].autor);
    }
}

void put_livro(Livro livros[], int total) {
    if (total == 0) {
        printf("Nenhum livro para atualizar.\n");
        return;
    }

    get_livros(livros, total);

    int indice;
    printf("Digite o número do livro que deseja atualizar: ");
    if (scanf("%d", &indice) != 1) {
        printf("Entrada inválida.\n");
        limpar_buffer();
        return;
    }
    limpar_buffer();

    if (indice < 1 || indice > total) {
        printf("Número fora do intervalo.\n");
        return;
    }

    int pos = indice - 1;
    ler_texto("Nome do livro: ", livros[pos].titulo, TAM_STR);
    ler_texto("Autor: ", livros[pos].autor, TAM_STR);

    printf("Livro atualizado com sucesso!\n");
}

void del_livro(Livro livros[], int *total) {
    if (*total == 0) {
        printf("Nenhum livro para deletar. /n");
        return;
    }

    get_livros(livros, *total);

    int indice;
    printf("Digite o número do livro que deseja deletar: ");
    if (scanf("%d", &indice) != 1) {
        printf("Entrada inválida.\n");
        limpar_buffer();
        return;
    }
    limpar_buffer();

    if (indice < 1 || indice > *total) {
        printf("Número fora do intervalo.\n");
        return;
    }

    int pos = indice - 1;

    for (int i = pos; i < *total - 1; i++) {
        livros[i] = livros[i + 1];
    }

    (*total)--;
    printf("Livro deletado com sucesso!\n");
}

int main() {

    Livro livros[MAX_LIVROS];
    int total = 0;
    int opcao = -1;

    while (opcao != 0) {
        printf("\n=== Controle de Livros Lidos ===\n");
        printf("1. Cadastrar livro\n");
        printf("2. Ver todos os livros\n");
        printf("3. Atualizar livro\n");
        printf("4. Deletar livro\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Digite um número válido.\n");
            limpar_buffer();
            opcao = -1;
            continue;
        }
        limpar_buffer();

        switch (opcao) {
            case 1:
                add_livro(livros, &total);
                break;
            case 2:
                get_livros(livros, total);
                break;
            case 3:
                put_livro(livros, total);
                break;
            case 4:
                del_livro(livros, &total);
                break;
            case 0:
                printf("Até mais.\n");
                break;
            default:
                printf("Opção inválida.\n");
        }
    }

    return 0;
}
