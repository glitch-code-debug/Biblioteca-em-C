#include <stdlib.h>
#include "BancoDeDados/BancoDeDados.h"
#include "Interface/Interface.h"

int main(void) {
    if (!inicializarBancoDeDados()) {
        return EXIT_FAILURE;
    }

    iniciarInterface();
    fecharBancoDeDados();

    return 0;
}
