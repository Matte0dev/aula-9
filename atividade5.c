#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char titulo[12];
    int zona;
} Eleitor;

typedef struct {
    Eleitor eleitor;   // struct dentro de struct
    int numero_voto;
} Cedula;

// a) adiciona um voto aumentando o vetor com realloc
Cedula *adicionarVoto(Cedula *votos, int *qtd) {
    votos = (Cedula *) realloc(votos, (*qtd + 1) * sizeof(Cedula));

    printf("\nVoto %d\n", *qtd + 1);
    printf("Titulo do eleitor: ");
    scanf(" %11s", votos[*qtd].eleitor.titulo);
    printf("Zona: ");
    scanf("%d", &votos[*qtd].eleitor.zona);
    printf("Numero do voto: ");
    scanf("%d", &votos[*qtd].numero_voto);

    *qtd = *qtd + 1;
    return votos;
}

// c) le o arquivo inteiro de uma vez
Cedula *recuperarVotos(int *qtd) {
    FILE *arq = fopen("urnas.bin", "rb");
    if (arq == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return NULL;
    }

    // descobre o tamanho do arquivo
    fseek(arq, 0, SEEK_END);
    long tamanho = ftell(arq);
    fseek(arq, 0, SEEK_SET);

    *qtd = tamanho / sizeof(Cedula);

    // aloca exatamente o espaco necessario e le tudo
    Cedula *votos = (Cedula *) malloc(tamanho);
    fread(votos, sizeof(Cedula), *qtd, arq);
    fclose(arq);
    return votos;
}

int main() {
    Cedula *votos = NULL;
    int qtd = 0, i;
    int continuar = 1;

    while (continuar == 1) {
        votos = adicionarVoto(votos, &qtd);
        printf("Adicionar outro voto? (1 = sim, 0 = nao): ");
        scanf("%d", &continuar);
    }

    // b) salva a lista no arquivo binario
    FILE *arq = fopen("urnas.bin", "wb");
    if (arq == NULL) {
        printf("Erro ao abrir o arquivo!\n");
        return 1;
    }
    fwrite(votos, sizeof(Cedula), qtd, arq);
    fclose(arq);
    free(votos);

    // recupera do arquivo e mostra
    int qtdLidos;
    Cedula *lidos = recuperarVotos(&qtdLidos);
    if (lidos != NULL) {
        printf("\n%d voto(s) recuperado(s) de urnas.bin:\n", qtdLidos);
        for (i = 0; i < qtdLidos; i++) {
            printf("Titulo: %s | Zona: %d | Voto: %d\n",
                   lidos[i].eleitor.titulo, lidos[i].eleitor.zona, lidos[i].numero_voto);
        }
    }

    free(lidos);
    return 0;
}
