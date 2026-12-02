#include <stdio.h>

struct Produto {
    int codigo;
    char nome[50];
    float preco;
};

int main() {
    struct Produto produtos[3];
    int i;

    // a) recebe os 3 produtos
    for (i = 0; i < 3; i++) {
        printf("Produto %d\n", i + 1);
        printf("Codigo: ");
        scanf("%d", &produtos[i].codigo);
        printf("Nome: ");
        scanf(" %[^\n]", produtos[i].nome);
        printf("Preco: ");
        scanf("%f", &produtos[i].preco);
    }

    // b) salva no arquivo de texto (um produto por linha)
    FILE *arq = fopen("estoque.txt", "w");
    if (arq == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return 1;
    }
    for (i = 0; i < 3; i++) {
        fprintf(arq, "%d;%s;%.2f\n", produtos[i].codigo, produtos[i].nome, produtos[i].preco);
    }
    fclose(arq);

    // c) abre de novo para leitura e mostra na tela
    arq = fopen("estoque.txt", "r");
    if (arq == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return 1;
    }

    struct Produto p;
    printf("\n%-8s %-20s %s\n", "CODIGO", "NOME", "PRECO");
    printf("----------------------------------------\n");
    while (fscanf(arq, "%d;%[^;];%f\n", &p.codigo, p.nome, &p.preco) == 3) {
        printf("%-8d %-20s R$ %.2f\n", p.codigo, p.nome, p.preco);
    }
    fclose(arq);

    return 0;
}
