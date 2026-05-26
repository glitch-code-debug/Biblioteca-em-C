#include <stdio.h>
#include "Inteligencia.h"

void recomendarLivro(Biblioteca *bib) {
    if (bib == NULL || bib->quantidade == 0) {
        printf("Nenhuma recomendacao disponivel.\n");
        return;
    }

    for (int i = 0; i < bib->quantidade; i++) {
        if (!bib->livros[i].ja_lido) {
            printf("Recomendacao: %s de %s\n",
                   bib->livros[i].titulo,
                   bib->livros[i].autor);
            return;
        }
    }

    printf("Todos os livros ja foram lidos.\n");
}
