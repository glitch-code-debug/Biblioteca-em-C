# Biblioteca Online

Projeto academico em C para terminal, com CRUD de livros, estatisticas,
recomendacao e persistencia em SQLite.

## Estrutura

```text
Biblioteca-Academica/
|-- Base/
|   |-- Livro.c
|   `-- Livro.h
|-- Crud/
|   |-- Crud.c
|   `-- Crud.h
|-- BancoDeDados/
|   |-- BancoDeDados.c
|   |-- BancoDeDados.h
|   |-- sqlite3.c
|   `-- sqlite3.h
|-- Estatistica/
|   |-- Estatistica.c
|   `-- Estatistica.h
|-- Inteligencia/
|   |-- Inteligencia.c
|   `-- Inteligencia.h
|-- Interface/
|   |-- Interface.c
|   `-- Interface.h
|-- Main.c
|-- Makefile
`-- README.md
```

## Onde cada funcao ficou

| Funcao | Arquivo atual |
| --- | --- |
| `criarLivro` | `Base/Livro.c` |
| `liberarLivro` | `Base/Livro.c` |
| `criarBiblioteca` | `Base/Livro.c` |
| `expandirBiblioteca` | `Base/Livro.c` |
| `liberarBiblioteca` | `Base/Livro.c` |
| `adicionarLivro` | `Crud/Crud.c` |
| `listarLivros` | `Crud/Crud.c` |
| `buscarLivroPorId` | `Crud/Crud.c` |
| `removerLivroPorId` | `Crud/Crud.c` |
| `registrarLeitura` | `Crud/Crud.c` |
| `mostrarEstatisticas` | `Estatistica/Estatistica.c` |
| `recomendarLivro` | `Inteligencia/Inteligencia.c` |
| `iniciarInterface` | `Interface/Interface.c` |
| `main` | `Main.c` |
| `inicializarBancoDeDados` | `BancoDeDados/BancoDeDados.c` |

## Modulos

- `Base`: estruturas principais, entidades base e memoria dinamica.
- `Crud`: cadastro, listagem, busca, remocao e marcacao de leitura.
- `BancoDeDados`: persistencia SQLite, criacao das tabelas e carga inicial.
- `Estatistica`: funcoes de analise e metricas por genero.
- `Inteligencia`: logica de recomendacao.
- `Interface`: menus e interacao com usuario.

## Persistencia SQLite

O projeto usa a amalgamation local do SQLite em `BancoDeDados/sqlite3.c` e
`BancoDeDados/sqlite3.h`. Por isso, nao e necessario instalar `sqlite3.h` nem
`libsqlite3` no sistema.

Ao iniciar, o programa cria o arquivo `biblioteca.db` quando ele ainda nao
existe, cria as tabelas e carrega os dados iniciais vindos do SQL legado:
categorias e 41 livros. Cadastros, remocoes e marcacoes de leitura sao
persistidos nesse arquivo.

## Compilar

Com GCC/MinGW instalado:

```sh
make
```

No Windows com MinGW, tambem pode ser usado:

```sh
mingw32-make
```

Ou diretamente:

```sh
gcc -Wall -Wextra -std=c11 -pedantic -D_WIN32_WINNT=0x0601 Main.c Base/Livro.c Crud/Crud.c BancoDeDados/BancoDeDados.c BancoDeDados/sqlite3.c Estatistica/Estatistica.c Inteligencia/Inteligencia.c Interface/Interface.c -o biblioteca
```

## Executar

No Linux/macOS ou terminal com ambiente semelhante:

```sh
./biblioteca
```

No Windows:

```sh
.\biblioteca.exe
```
