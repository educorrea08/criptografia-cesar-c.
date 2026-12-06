# Criptografia Simples em C – Cifra de César + Sequência Numérica

Projeto da disciplina **Algoritmos e Pensamento Computacional** (UNICID, 2026.2), Atividade 2 da A2.
Professor: Francisco de Assis Cavallaro.

## Integrantes

| Nome | RA |
|------|----|
| Eduardo Correa Pinto | 47674245 |
| Igor Hideki | 47658673 |

## Sobre o projeto

Programa em linguagem C que criptografa e descriptografa textos usando **duas camadas**:

1. **Cifra de César com deslocamento fixo** (`SHIFT = 3`).
2. **Deslocamento dinâmico:** a cada letra, soma-se um termo de uma sequência numérica escolhida pelo usuário (PA, PG, Fibonacci ou Números Primos).

O deslocamento total da letra de posição `n` é:

```
deslocamento(n) = (SHIFT + termo(n)) % 26
```

Cada execução grava o resultado em arquivo e registra um log.

## Sequências numéricas

| Sequência | Definição usada | Primeiros termos |
|-----------|-----------------|------------------|
| PA | a₁ = 1, razão 2 | 1, 3, 5, 7, 9 … |
| PG | a₁ = 2, razão 2 | 2, 4, 8, 16, 32 … |
| Fibonacci | F₁ = F₂ = 1 | 1, 1, 2, 3, 5, 8 … |
| Primos | n-ésimo número primo | 2, 3, 5, 7, 11 … |

Na PG e em Fibonacci os termos são reduzidos módulo 26 a cada passo, para evitar estouro de `int` em textos longos. Isso não altera o resultado da cifra, pois o deslocamento já é módulo 26.

## Como funciona

- Só as letras de `A` a `Z` são cifradas. Maiúsculas e minúsculas são preservadas.
- Espaços, números, pontuação e acentos permanecem inalterados.
- A posição `n` conta apenas as letras do texto.
- Para descriptografar, o mesmo deslocamento é **subtraído**, usando a mesma sequência.

## Como compilar e executar

Requisito: compilador GCC (ou outro compilador C).

```bash
gcc atividade2_criptografia.c -o cripto
./cripto          # Linux/macOS
cripto.exe        # Windows
```

## Exemplo de uso

```
=== CRIPTOGRAFIA: CESAR + SEQUENCIA NUMERICA ===
1 - Criptografar
2 - Descriptografar
0 - Sair
Escolha: 1
Sequencia numerica: 1 - PA, 2 - PG, 3 - Fibonacci, 4 - Primos
Escolha: 1
Digite o texto: Ola Mundo, Algoritmos 2026!
Resultado: Sri Wgbtg, Uheotmzuye 2026!
```

Texto original: `Ola Mundo, Algoritmos 2026!`

| Sequência | Texto criptografado |
|-----------|---------------------|
| PA | `Sri Wgbtg, Uheotmzuye 2026!` |
| PG | `Tsl Fdcen, Vydfwpefxh 2026!` |
| Fibonacci | `Spf Scytm, Lruftyiocf 2026!` |
| Primos | `Tri Widxk, Arocjcrqye 2026!` |

Em todos os casos, a descriptografia com a mesma sequência devolve o texto original.

## Arquivos gerados

| Arquivo | Conteúdo |
|---------|----------|
| `saida_criptografia.txt` | Entrada e saída de cada operação |
| `log_execucao.txt` | Data/hora, operação, sequência, shift e quantidade de caracteres |

Exemplo de linha do log:

```
06/12/2026 22:52:48 | criptografar | sequencia=PA | shift=3 | caracteres=27
```

## Estrutura do repositório

```
.
├── atividade2_criptografia.c
├── README.md
└── .gitignore
```

## Organização do código

| Função | Responsabilidade |
|--------|------------------|
| `termo_pa`, `termo_pg`, `termo_fib`, `termo_primo` | Calculam o n-ésimo termo de cada sequência |
| `termo` | Escolhe a sequência conforme a opção do usuário |
| `processar` | Criptografa ou descriptografa o texto, letra por letra |
| `gravar_resultado` / `gravar_log` | Gravam a saída e o log em arquivo |
| `main` | Menu e fluxo do programa |

## Limitações

- Letras acentuadas (á, ç, ã…) não são cifradas.
- Texto de até 1000 caracteres por operação.
- A cifra de César é didática e **não é segura** para proteger dados reais.

## Conceitos aplicados

Estruturas de repetição e decisão, funções, vetores de caracteres (strings), manipulação de arquivos, progressões aritmética e geométrica, sequência de Fibonacci e números primos.
