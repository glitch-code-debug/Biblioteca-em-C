CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -pedantic
SQLITE_CFLAGS = -std=c11 -D_WIN32_WINNT=0x0601 -w
LDFLAGS =
LDLIBS =
ifeq ($(OS),Windows_NT)
TARGET = biblioteca.exe
CLEAN = powershell -NoProfile -Command "$$items = @('$(TARGET)','biblioteca') + '$(OBJECTS)'.Split(' '); Remove-Item -Force -ErrorAction SilentlyContinue $$items; exit 0"
else
TARGET = biblioteca
CLEAN = rm -f $(TARGET) $(TARGET).exe $(OBJECTS)
endif
PROJECT_SOURCES = Main.c \
                  Base/Livro.c \
                  Crud/Crud.c \
                  BancoDeDados/BancoDeDados.c \
                  Estatistica/Estatistica.c \
                  Inteligencia/Inteligencia.c \
                  Interface/Interface.c
SQLITE_SOURCE = BancoDeDados/sqlite3.c
OBJECTS = $(PROJECT_SOURCES:.c=.o) $(SQLITE_SOURCE:.c=.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS) $(LDLIBS)

BancoDeDados/sqlite3.o: BancoDeDados/sqlite3.c BancoDeDados/sqlite3.h
	$(CC) $(SQLITE_CFLAGS) -c BancoDeDados/sqlite3.c -o BancoDeDados/sqlite3.o

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(CLEAN)
