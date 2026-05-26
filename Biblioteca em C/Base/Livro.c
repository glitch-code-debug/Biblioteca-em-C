#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Livro.h"

static void verificarMemoria(void *ponteiro) {
    if (ponteiro == NULL) {
        fprintf(stderr, "Erro: memoria insuficiente.\n");
        exit(EXIT_FAILURE);
    }
}

static char *duplicarTexto(const char *texto) {
    if (texto == NULL) {
        texto = "";
    }

    char *copia = (char*) malloc(strlen(texto) + 1);
    if (copia == NULL) {
        fprintf(stderr, "Erro: memoria insuficiente para criar livro.\n");
        exit(EXIT_FAILURE);
    }

    strcpy(copia, texto);
    return copia;
}

Livro criarLivro(int id, int ano_de_publicacao, int quantidade_de_paginas,
                 int ja_lido, char *titulo, char *autor, char *genero) {

    Livro livro;

    livro.id = id;
    livro.titulo = duplicarTexto(titulo);
    livro.autor = duplicarTexto(autor);
    livro.genero = duplicarTexto(genero);
    livro.ano_de_publicacao = ano_de_publicacao;
    livro.quantidade_de_paginas = quantidade_de_paginas;
    livro.ja_lido = ja_lido;

    return livro;
}

void liberarLivro(Livro *livro) {
    if (livro == NULL) {
        return;
    }

    free(livro->titulo);
    free(livro->autor);
    free(livro->genero);

    livro->titulo = NULL;
    livro->autor = NULL;
    livro->genero = NULL;
}

Biblioteca* criarBiblioteca(int capacidadeInicial) {
    if (capacidadeInicial <= 0) {
        capacidadeInicial = 1;
    }

    Biblioteca *bib = (Biblioteca*) malloc(sizeof(Biblioteca));
    verificarMemoria(bib);

    bib->livros = (Livro*) malloc(capacidadeInicial * sizeof(Livro));
    if (bib->livros == NULL) {
        free(bib);
        verificarMemoria(NULL);
    }

    bib->quantidade = 0;
    bib->capacidade = capacidadeInicial;
    return bib;
}

void expandirBiblioteca(Biblioteca *bib) {
    if (bib == NULL) {
        return;
    }

    int novaCapacidade = bib->capacidade * 2;
    Livro *livrosExpandidos = (Livro*) realloc(bib->livros, novaCapacidade * sizeof(Livro));
    verificarMemoria(livrosExpandidos);

    bib->livros = livrosExpandidos;
    bib->capacidade = novaCapacidade;
}

void liberarBiblioteca(Biblioteca *bib) {
    if (bib == NULL) {
        return;
    }

    for (int i = 0; i < bib->quantidade; i++) {
        liberarLivro(&bib->livros[i]);
    }

    free(bib->livros);
    free(bib);
}
