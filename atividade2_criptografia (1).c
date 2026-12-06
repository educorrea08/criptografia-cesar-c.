/*
 * Atividade 2 - Criptografia Simples (Cifra de Cesar + Sequencia Numerica)
 *
 * Duas camadas de criptografia:
 *   1) Cifra de Cesar com deslocamento FIXO (SHIFT)
 *   2) Deslocamento DINAMICO: a cada letra soma-se um termo de uma sequencia
 *      numerica escolhida (PA, PG, Fibonacci ou Primos)
 *
 * Deslocamento total da letra de posicao n = (SHIFT + termo(n)) % 26
 * Somente letras A-Z/a-z sao cifradas (maiuscula/minuscula preservadas);
 * espacos, numeros, pontuacao e acentos permanecem inalterados.
 *
 * A saida e gravada em arquivo e cada execucao gera uma linha de log.
 * Compilar: gcc atividade2_criptografia.c -o cripto
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define SHIFT        3                         /* deslocamento fixo de Cesar */
#define TAM_MAX      1000
#define ARQ_SAIDA    "saida_criptografia.txt"
#define ARQ_LOG      "log_execucao.txt"

enum { SEQ_PA = 1, SEQ_PG, SEQ_FIB, SEQ_PRIMOS };

/* ---------------- sequencias numericas (n comeca em 1) ---------------- */

/* PA: a1 = 1, razao 2  ->  1, 3, 5, 7, ... */
int termo_pa(int n) { return 1 + (n - 1) * 2; }

/* PG: a1 = 2, razao 2  ->  2, 4, 8, 16, ... (reduz modulo 26 a cada passo
   para evitar estouro de int em textos longos) */
int termo_pg(int n) {
    int i, t = 2;
    for (i = 1; i < n; i++) t = (t * 2) % 26;
    return t;
}

/* Fibonacci: 1, 1, 2, 3, 5, 8, ... (tambem modulo 26 a cada passo) */
int termo_fib(int n) {
    int i, a = 1, b = 1, c;
    if (n <= 2) return 1;
    for (i = 3; i <= n; i++) { c = (a + b) % 26; a = b; b = c; }
    return b;
}

int eh_primo(int x) {
    int d;
    if (x < 2) return 0;
    for (d = 2; d * d <= x; d++)
        if (x % d == 0) return 0;
    return 1;
}

/* Primos: 2, 3, 5, 7, 11, ... (n-esimo primo) */
int termo_primo(int n) {
    int cont = 0, x = 1;
    while (cont < n) { x++; if (eh_primo(x)) cont++; }
    return x;
}

int termo(int seq, int n) {
    switch (seq) {
    case SEQ_PA:     return termo_pa(n);
    case SEQ_PG:     return termo_pg(n);
    case SEQ_FIB:    return termo_fib(n);
    case SEQ_PRIMOS: return termo_primo(n);
    }
    return 0;
}

const char *nome_seq(int seq) {
    switch (seq) {
    case SEQ_PA:     return "PA";
    case SEQ_PG:     return "PG";
    case SEQ_FIB:    return "Fibonacci";
    case SEQ_PRIMOS: return "Primos";
    }
    return "?";
}

/* ---------------- criptografia ---------------- */

/* sentido = +1 criptografa, -1 descriptografa */
void processar(const char *entrada, char *saida, int seq, int sentido) {
    int i, n = 0;                       /* n conta apenas as letras */
    for (i = 0; entrada[i] != '\0'; i++) {
        unsigned char c = entrada[i];
        if (isalpha(c) && c < 128) {
            char base = isupper(c) ? 'A' : 'a';
            n++;
            int desloc = (SHIFT + termo(seq, n)) % 26;
            int pos = (c - base + sentido * desloc) % 26;
            if (pos < 0) pos += 26;
            saida[i] = base + pos;
        } else {
            saida[i] = c;
        }
    }
    saida[i] = '\0';
}

/* ---------------- arquivos ---------------- */

void gravar_resultado(const char *rotulo, const char *entrada, const char *saida) {
    FILE *f = fopen(ARQ_SAIDA, "a");
    if (!f) { printf("Aviso: nao foi possivel gravar %s\n", ARQ_SAIDA); return; }
    fprintf(f, "[%s]\nEntrada: %s\nSaida:   %s\n\n", rotulo, entrada, saida);
    fclose(f);
}

void gravar_log(const char *operacao, int seq, size_t tamanho) {
    char data[30];
    time_t agora = time(NULL);
    FILE *f = fopen(ARQ_LOG, "a");
    if (!f) return;
    strftime(data, sizeof data, "%d/%m/%Y %H:%M:%S", localtime(&agora));
    fprintf(f, "%s | %s | sequencia=%s | shift=%d | caracteres=%zu\n",
            data, operacao, nome_seq(seq), SHIFT, tamanho);
    fclose(f);
}

/* ---------------- entrada de dados ---------------- */

int escolher_sequencia(void) {
    int op = 0;
    char linha[20];
    printf("Sequencia numerica:\n 1 - PA\n 2 - PG\n 3 - Fibonacci\n 4 - Primos\nEscolha: ");
    if (fgets(linha, sizeof linha, stdin)) sscanf(linha, "%d", &op);
    return (op >= 1 && op <= 4) ? op : 0;
}

void ler_texto(const char *msg, char *buf, int tam) {
    printf("%s", msg);
    if (!fgets(buf, tam, stdin)) buf[0] = '\0';
    buf[strcspn(buf, "\n")] = '\0';
}

int main(void) {
    char linha[20], entrada[TAM_MAX], saida[TAM_MAX];
    int opcao = -1;

    do {
        printf("\n=== CRIPTOGRAFIA: CESAR + SEQUENCIA NUMERICA ===\n");
        printf("1 - Criptografar\n2 - Descriptografar\n0 - Sair\nEscolha: ");
        if (!fgets(linha, sizeof linha, stdin)) break;
        if (sscanf(linha, "%d", &opcao) != 1) opcao = -1;

        if (opcao == 1 || opcao == 2) {
            int seq = escolher_sequencia();
            if (!seq) { printf("Sequencia invalida.\n"); continue; }

            ler_texto("Digite o texto: ", entrada, TAM_MAX);
            if (entrada[0] == '\0') { printf("Texto vazio.\n"); continue; }

            processar(entrada, saida, seq, opcao == 1 ? +1 : -1);
            printf("Resultado: %s\n", saida);

            gravar_resultado(opcao == 1 ? "CRIPTOGRAFADO" : "DESCRIPTOGRAFADO",
                             entrada, saida);
            gravar_log(opcao == 1 ? "criptografar" : "descriptografar",
                       seq, strlen(entrada));
        } else if (opcao != 0) {
            printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    printf("Encerrado. Resultados em %s e log em %s.\n", ARQ_SAIDA, ARQ_LOG);
    return 0;
}
