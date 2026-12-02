#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int registro;
    int horas_aula;
} Professor;

// le o arquivo inteiro de volta para um novo array dinamico
Professor *lerProfessores(int n) {
    Professor *lista = (Professor *) malloc(n * sizeof(Professor));
    FILE *arq = fopen("folha.dat", "rb");
    if (arq == NULL || lista == NULL) {
        printf("Erro ao ler o arquivo!\n");
        free(lista);
        return NULL;
    }
    fread(lista, sizeof(Professor), n, arq);
    fclose(arq);
    return lista;
}

int main() {
    int n, i;

    printf("Quantos professores deseja cadastrar? ");
    scanf("%d", &n);

    // aloca o array de professores
    Professor *profs = (Professor *) malloc(n * sizeof(Professor));

    for (i = 0; i < n; i++) {
        printf("\nProfessor %d\n", i + 1);
        printf("Registro: ");
        scanf("%d", &profs[i].registro);
        printf("Horas-aula: ");
        scanf("%d", &profs[i].horas_aula);
    }

    // buffer bruto de bytes
    char *buffer = (char *) malloc(n * sizeof(Professor));

    // copia o array inteiro para o buffer
    memcpy(buffer, profs, n * sizeof(Professor));

    // grava tudo com um unico fwrite
    FILE *arq = fopen("folha.dat", "wb");
    if (arq == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return 1;
    }
    fwrite(buffer, n * sizeof(Professor), 1, arq);
    fclose(arq);

    // le de volta usando a funcao
    Professor *lidos = lerProfessores(n);
    if (lidos != NULL) {
        printf("\nProfessores lidos do arquivo folha.dat:\n");
        for (i = 0; i < n; i++) {
            printf("Registro: %d | Horas-aula: %d\n", lidos[i].registro, lidos[i].horas_aula);
        }
    }

    free(profs);
    free(buffer);
    free(lidos);
    return 0;
}
