#ifndef CRUD_H
#define CRUD_H

#include "../Base/Livro.h"
#include "../BancoDeDados/BancoDeDados.h"

/* Mantem Interface.c intacto e carrega o banco quando a interface cria a Biblioteca. */
#define criarBiblioteca(capacidadeInicial) criarBibliotecaComBanco(capacidadeInicial)

void adicionarLivro(Biblioteca *bib, Livro livro);
void listarLivros(Biblioteca *bib);
Livro* buscarLivroPorId(Biblioteca *bib, int id);
int removerLivroPorId(Biblioteca *bib, int id);
int registrarLeitura(Biblioteca *bib, int id);

#endif
