# Quebra-cabeça de 15 peças em C

O clássico quebra-cabeça de peças deslizantes, jogado no terminal. O tabuleiro 4×4 tem 15 peças, marcadas com as letras de `A` a `O`, e uma posição vazia. O jogo começa embaralhado, e o objetivo é colocar as letras em ordem deslizando as peças para o espaço vazio.

Trabalho 2 da disciplina **ELC1065 – Laboratório de Programação I** da Universidade Federal de Santa Maria (UFSM), semestre 2026/1, ministrada pelo prof. Benhur Stein.

## Sobre o trabalho

A proposta, descrita no [enunciado do professor](https://github.com/BenhurUFSM/l126a/blob/main/Trabalhos/t2.md), era implementar o jogo a partir de um conjunto de funções pedidas:

- o tabuleiro é um **vetor de 16 posições** que representa uma matriz 4×4, linha por linha, e a posição vazia é a que contém o número 15;
- funções para preencher o vetor em ordem, procurar um número, verificar se o vetor está em ordem e mover a posição vazia para cima, para baixo, para a esquerda ou para a direita, sem sair do tabuleiro;
- funções para fazer um movimento aleatório e para embaralhar o tabuleiro com vários desses movimentos, o que garante que o jogo sempre tenha solução;
- o programa principal desenha o tabuleiro, lê uma tecla e executa o movimento, até o quebra-cabeça ser resolvido ou o jogador sair.

## Como jogar

O tabuleiro aparece desenhado com cores no terminal. Cada tecla desliza para a posição vazia a peça que está ao lado dela, na direção da tecla:

| Direção | Teclas |
| ------- | ------ |
| Para cima | `w`, `c` ou seta para cima |
| Para a esquerda | `a`, `e` ou seta para a esquerda |
| Para baixo | `s`, `b` ou seta para baixo |
| Para a direita | `d` ou seta para a direita |
| Sair | `q` ou `Q` |

O quebra-cabeça está resolvido quando as letras ficam em ordem, de `A` a `O`, com a posição vazia no canto inferior direito:

```
A B C D
E F G H
I J K L
M N O
```

## Como compilar e executar

Requisitos: compilador C (`cc`, `gcc` ou `clang`), `make` e um terminal com o programa `stty` (presente no macOS e no Linux) e com suporte a cores de 24 bits (*true color*), como o terminal do VS Code, o iTerm2 ou a maioria dos terminais do Linux.

```sh
make          # compila e gera o executável quebra-cabeca
make run      # compila e executa
make debug    # compila com AddressSanitizer e UndefinedBehaviorSanitizer
make clean    # apaga o executável
```

## Estrutura do repositório

```
.
├── quebra-cabeca.c     # o jogo completo: tabuleiro, movimentos e desenho
└── Makefile
```

## Autor

Caetano Facco da Rosa
