# Batalha Naval em C

Um jogo simples de Batalha Naval desenvolvido em C para estudantes iniciantes.

## Como compilar e executar

### No terminal (macOS/Linux):
```bash
gcc batalha_naval.c -o batalha_naval
./batalha_naval
```

### No Windows (usando MinGW ou Dev-C++):
```bash
gcc batalha_naval.c -o batalha_naval.exe
batalha_naval.exe
```

## Como jogar

1. O jogo posiciona automaticamente 5 navios em um tabuleiro 10x10
2. Você tem 30 tentativas para afundar todos os navios
3. Digite as coordenadas (linha e coluna) para atirar
4. O jogo mostra se você acertou ou errou
5. Vença afundando todos os navios!

## Legenda

- `~` = Água
- `O` = Tiro na água (errou)
- `X` = Navio afundado (acertou)

## Conceitos de programação utilizados

- Arrays bidimensionais
- Funções
- Estruturas (struct)
- Loops (while, for)
- Condicionais (if/else)
- Biblioteca stdlib.h para números aleatórios
- Biblioteca time.h para semente aleatória

## Melhorias possíveis

- Adicionar diferentes tamanhos de navios
- Permitir que o jogador posicione seus próprios navios
- Adicionar modo multiplayer
- Interface gráfica
- Salvar pontuação
