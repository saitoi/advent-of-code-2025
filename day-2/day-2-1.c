#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>

long long parse_string_ate_n(const char *string, size_t n) {
    long long valor_total = 0;
    for (size_t i = 0; i < n; ++i) {
        if (string[i] < '0' || string[i] > '9')
            return -1;
        valor_total = (10 * valor_total) + (long long)(string[i] - '0');
    }
    return valor_total;
}

void soma_minimo_lado_esq(char *string, size_t n, size_t buf_size) {
    printf("Tam buffer: %zu\n", buf_size);
    printf("String original: %s\n", string);
    printf("String original: %s\n", string);
    long long lado_esquerdo = parse_string_ate_n(string, n);
    long long lado_direito = strtoll(&string[n], NULL, 10);
    lado_esquerdo++;
    printf("Lado esquerdo: %lld\n", lado_esquerdo);
    printf("Lado direito: %lld\n", lado_direito);
    snprintf(string, buf_size, "%lld%lld", lado_esquerdo, lado_direito);
    printf("String final: %s\n", string);
}

int main(void) {
    int fd;
    long long soma_invalidos = 0;
    char *data;
    const char *filename = "./input.txt";
    struct stat st;

    if ((fd = open(filename, O_RDONLY)) == -1) {
        perror("open");
        return 1;
    }

    if (fstat(fd, &st) == -1) {
        perror("fstat");
        return 1;
    }

    data = mmap(NULL, st.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (data == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    int qtd_consumida = 0;
    for (size_t i = 0; i < (size_t)st.st_size; i += (size_t)qtd_consumida) {
        int matched;
        char valor_minimo_string[32];
        long long valor_minimo = 0, valor_minimo_atual = 0, valor_maximo = 0;
        size_t qtd_digitos = 0, indice_meio = 0;

        // Match 1. Contém vírgula
        matched = sscanf(&data[i], "%31[^-]-%lld,%n",
                             valor_minimo_string,
                             &valor_maximo,
                             &qtd_consumida);

        // Match 2. Sem vírgula
        if (matched != 2 || qtd_consumida <= 0) {
            matched = sscanf(&data[i], "%31[^-]-%lld%n",
                            valor_minimo_string,
                            &valor_maximo,
                            &qtd_consumida);
            if (matched != 2 || qtd_consumida <= 0) {
                break;  // Fim do arquivo
            }
        }

        printf("Processando range %s-%lld\n", valor_minimo_string, valor_maximo);
        // Dentro de um intervalo
        valor_minimo_atual = valor_minimo = strtoll(valor_minimo_string, NULL, 10);
        printf("---------EXTERNO---------\n");
        while (valor_minimo_atual < valor_maximo) {
            printf("---------INTERNO---------\n");
            printf("Valor mínimo: %s\n", valor_minimo_string);
            size_t qtd_digitos = strlen(valor_minimo_string);
            indice_meio = qtd_digitos / 2;
            printf("Qtd dígitos: %zu, Índice do meio: %zu\n", qtd_digitos, indice_meio);
            printf("Valor inteiro do indice meio: %d\n", valor_minimo_string[indice_meio-1]); // Fluxo 1.
            // Número ímpar: Atualize para próximo múltiplo de 10^2k
            if ((qtd_digitos % 2) != 0 || valor_minimo_string[indice_meio-1] == 58) {
                int v = 1;
                for (int j = 0; j < qtd_digitos; ++j) v *= 10;
                snprintf(valor_minimo_string, sizeof(valor_minimo_string), "%d", v);
                valor_minimo_atual = strtoll(valor_minimo_string, NULL, 10);
                continue;
            }
            // Fluxo 2.
            // Número par: Divide ao meio, duplica o lado esquerdo para direita
            for (size_t k = 0, j = indice_meio; k < indice_meio; ++k, ++j)
                valor_minimo_string[j] = valor_minimo_string[k];
            printf("Valor minimo string duplicada: %s\n", valor_minimo_string);
            // Caso a. Valor de string duplicada é menor que valor mínimo
            // Se valor esquerdo for 99, 9999.. então o valor duplicado seria 9999, 99999999..
            // Logo, o valor mínimo do intervalo é necessaariamente inferior à versão duplicada.
            valor_minimo_atual = strtoll(valor_minimo_string, NULL, 10);
            soma_minimo_lado_esq(valor_minimo_string, indice_meio, sizeof(valor_minimo_string));
            if (valor_minimo_atual < valor_minimo || valor_minimo_atual > valor_maximo)
                continue;
            // Caso b. Maior ou igual ao valor mínimo do intervalo
            printf("Somando: %lld\n", valor_minimo_atual);
            soma_invalidos += valor_minimo_atual;
        }
    }

    printf("%lld\n", soma_invalidos);

    munmap(data, st.st_size);
    close(fd);
    return 0;
}
