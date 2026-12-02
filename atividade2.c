#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Funcionario {
    int id;
    char cargo[30];
    float salario;
};

int main() {
    // a) aloca o funcionario e preenche os dados
    struct Funcionario *original = (struct Funcionario *) malloc(sizeof(struct Funcionario));
    if (original == NULL) {
        printf("Erro de memoria!\n");
        return 1;
    }

    printf("ID: ");
    scanf("%d", &original->id);
    printf("Cargo: ");
    scanf(" %[^\n]", original->cargo);
    printf("Salario: ");
    scanf("%f", &original->salario);

    // b) aloca o buffer de backup
    struct Funcionario *backup = (struct Funcionario *) malloc(sizeof(struct Funcionario));
    if (backup == NULL) {
        printf("Erro de memoria!\n");
        free(original);
        return 1;
    }

    // c) copia os dados com memcpy
    memcpy(backup, original, sizeof(struct Funcionario));

    // d) salva o backup no arquivo binario
    FILE *arq = fopen("backup_rh.bin", "wb");
    if (arq == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        free(original);
        free(backup);
        return 1;
    }
    fwrite(backup, sizeof(struct Funcionario), 1, arq);
    fclose(arq);

    printf("\nBackup salvo em backup_rh.bin:\n");
    printf("ID: %d | Cargo: %s | Salario: R$ %.2f\n", backup->id, backup->cargo, backup->salario);

    free(original);
    free(backup);
    return 0;
}
