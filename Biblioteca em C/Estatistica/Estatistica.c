#include <stdio.h>
#include <string.h>
#include "Estatistica.h"

static int mesmoGenero(const char *primeiro, const char *segundo) {
    if (primeiro == NULL) {
        primeiro = "";
    }

    if (segundo == NULL) {
        segundo = "";
    }

    return strcmp(primeiro, segundo) == 0;
}

static int generoJaContado(Biblioteca *bib, int indice) {
    for (int i = 0; i < indice; i++) {
        if (mesmoGenero(bib->livros[i].genero, bib->livros[indice].genero)) {
            return 1;
        }
    }

    return 0;
}

void mostrarEstatisticas(Biblioteca *bib) {
    if (bib == NULL || bib->quantidade == 0) {
        printf("Sem dados.\n");
        return;
    }

    int lidos = 0;

    for (int i = 0; i < bib->quantidade; i++) {
        if (bib->livros[i].ja_lido) {
            lidos++;
        }
    }

    printf("Total de livros: %d\n", bib->quantidade);
    printf("Livros lidos: %d\n", lidos);
    printf("Livros nao lidos: %d\n", bib->quantidade - lidos);

    float percentualLido = ((float) lidos / bib->quantidade) * 100.0f;
    printf("Percentual lido: %.2f%%\n", percentualLido);

    const char *generoMaisPopular = NULL;
    const char *generoMenosPopular = NULL;
    const char *generoMaisLido = NULL;

    int maiorQuantidade = 0;
    int menorQuantidade = 0;
    int maiorQuantidadeLida = 0;

    printf("\nEstatisticas por genero:\n");

    for (int i = 0; i < bib->quantidade; i++) {
        if (generoJaContado(bib, i)) {
            continue;
        }

        int totalDoGenero = 0;
        int lidosDoGenero = 0;

        for (int j = i; j < bib->quantidade; j++) {
            if (mesmoGenero(bib->livros[i].genero, bib->livros[j].genero)) {
                totalDoGenero++;

                if (bib->livros[j].ja_lido) {
                    lidosDoGenero++;
                }
            }
        }

        printf("%s: %d livro(s), %d lido(s), %d nao lido(s)\n",
               bib->livros[i].genero,
               totalDoGenero,
               lidosDoGenero,
               totalDoGenero - lidosDoGenero);

        if (generoMaisPopular == NULL || totalDoGenero > maiorQuantidade) {
            generoMaisPopular = bib->livros[i].genero;
            maiorQuantidade = totalDoGenero;
        }

        if (generoMenosPopular == NULL || totalDoGenero < menorQuantidade) {
            generoMenosPopular = bib->livros[i].genero;
            menorQuantidade = totalDoGenero;
        }

        if (generoMaisLido == NULL || lidosDoGenero > maiorQuantidadeLida) {
            generoMaisLido = bib->livros[i].genero;
            maiorQuantidadeLida = lidosDoGenero;
        }
    }

    printf("\nGenero mais popular: %s (%d livro(s))\n",
           generoMaisPopular,
           maiorQuantidade);
    printf("Genero menos popular: %s (%d livro(s))\n",
           generoMenosPopular,
           menorQuantidade);
    printf("Genero com mais livros lidos: %s (%d lido(s))\n",
           generoMaisLido,
           maiorQuantidadeLida);
}
