#include <stdio.h>
#include "Crud.h"

void adicionarLivro(Biblioteca *bib, Livro livro) {
    if (bib == NULL) {
        return;
    }

    if (bib->quantidade == bib->capacidade) {
        expandirBiblioteca(bib);
    }

    bib->livros[bib->quantidade] = livro;
    bib->quantidade++;

    if (!inserirLivroNoBanco(&livro)) {
        printf("Aviso: o livro foi mantido apenas nesta execucao.\n");
    }
}

void listarLivros(Biblioteca *bib) {
    if (bib == NULL || bib->quantidade == 0) {
        printf("Nenhum livro cadastrado.\n");
        return;
    }

    for (int i = 0; i < bib->quantidade; i++) {
        printf("ID: %d\n", bib->livros[i].id);
        printf("Titulo: %s\n", bib->livros[i].titulo);
        printf("Autor: %s\n", bib->livros[i].autor);
        printf("Genero: %s\n", bib->livros[i].genero);
        printf("Ano de Publicacao: %d\n", bib->livros[i].ano_de_publicacao);
        printf("Quantidade de Paginas: %d\n", bib->livros[i].quantidade_de_paginas);
        printf("Ja Lido?: %s\n\n", bib->livros[i].ja_lido ? "Sim" : "Nao");
    }
}

Livro* buscarLivroPorId(Biblioteca *bib, int id) {
    if (bib == NULL) {
        return NULL;
    }

    for (int i = 0; i < bib->quantidade; i++) {
        if (bib->livros[i].id == id) {
            return &bib->livros[i];
        }
    }

    return NULL;
}

int removerLivroPorId(Biblioteca *bib, int id) {
    if (bib == NULL) return 0;

    for (int i = 0; i < bib->quantidade; i++) {
        if (bib->livros[i].id == id) {
            if (!removerLivroDoBanco(id)) {
                printf("Aviso: nao foi possivel remover o livro do banco de dados.\n");
            }

            liberarLivro(&bib->livros[i]);

            for (int j = i; j < bib->quantidade - 1; j++) {
                bib->livros[j] = bib->livros[j + 1];
            }

            bib->quantidade--;
            return 1;
        }
    }

    return 0;
}

int registrarLeitura(Biblioteca *bib, int id) {
    Livro *livro = buscarLivroPorId(bib, id);

    if (livro == NULL) return 0;

    if (livro->ja_lido) return 2;

    if (!marcarLivroComoLidoNoBanco(id)) {
        printf("Aviso: nao foi possivel atualizar o livro no banco de dados.\n");
    }

    livro->ja_lido = 1;
    return 1;
}
