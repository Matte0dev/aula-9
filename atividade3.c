#include <stdio.h>

struct Cliente {
    int conta_corrente;
    char nome[50];
    float saldo;
};

int main() {
    struct Cliente c;
    int conta, achou = 0;
    float valor;

    // Se o arquivo ainda nao existir, cria com 3 clientes de exemplo
    FILE *arq = fopen("clientes.bin", "rb");
    if (arq == NULL) {
        struct Cliente exemplos[3] = {
            {101, "Ana", 500.0},
            {102, "Bruno", 1200.0},
            {103, "Carla", 80.0}
        };
        arq = fopen("clientes.bin", "wb");
        fwrite(exemplos, sizeof(struct Cliente), 3, arq);
        printf("Arquivo clientes.bin criado com 3 clientes de exemplo (contas 101, 102 e 103).\n\n");
    }
    fclose(arq);

    // a) pede a conta e o valor
    printf("Numero da conta: ");
    scanf("%d", &conta);
    printf("Valor (positivo = deposito, negativo = saque): ");
    scanf("%f", &valor);

    // b) abre em modo leitura/escrita
    arq = fopen("clientes.bin", "rb+");
    if (arq == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return 1;
    }

    // c) le registro por registro
    while (fread(&c, sizeof(struct Cliente), 1, arq) == 1) {
        if (c.conta_corrente == conta) {
            c.saldo = c.saldo + valor;

            // d) volta para o inicio desse registro e sobrescreve
            fseek(arq, -(long) sizeof(struct Cliente), SEEK_CUR);
            fwrite(&c, sizeof(struct Cliente), 1, arq);

            printf("\nSaldo atualizado!\n");
            printf("Cliente: %s | Novo saldo: R$ %.2f\n", c.nome, c.saldo);
            achou = 1;
            break;
        }
    }

    if (achou == 0) {
        printf("\nConta nao encontrada.\n");
    }

    fclose(arq);
    return 0;
}
