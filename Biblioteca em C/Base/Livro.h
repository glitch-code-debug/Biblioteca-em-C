#ifndef LIVRO_H
#define LIVRO_H

typedef struct {
    int id;
    int ano_de_publicacao;
    int quantidade_de_paginas;
    int ja_lido;
    char *titulo;
    char *autor;
    char *genero;
} Livro;

typedef struct {
    Livro *livros;
    int quantidade;
    int capacidade;
} Biblioteca;

Livro criarLivro(int id, int ano_de_publicacao, int quantidade_de_paginas,
                 int ja_lido, char *titulo, char *autor, char *genero);

void liberarLivro(Livro *livro);

Biblioteca* criarBiblioteca(int capacidadeInicial);
void expandirBiblioteca(Biblioteca *bib);
void liberarBiblioteca(Biblioteca *bib);

#endif
