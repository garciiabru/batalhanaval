#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAMANHO 10
#define NAVIOS 5

// Estrutura para representar uma posição no tabuleiro
typedef struct {
    int linha;
    int coluna;
} Posicao;

// Função para inicializar o tabuleiro
void inicializarTabuleiro(char tabuleiro[TAMANHO][TAMANHO]) {
    for (int i = 0; i < TAMANHO; i++) {
        for (int j = 0; j < TAMANHO; j++) {
            tabuleiro[i][j] = '~'; // '~' representa água
        }
    }
}

// Função para imprimir o tabuleiro
void imprimirTabuleiro(char tabuleiro[TAMANHO][TAMANHO]) {
    printf("\n   ");
    for (int j = 0; j < TAMANHO; j++) {
        printf("%d ", j);
    }
    printf("\n");
    
    for (int i = 0; i < TAMANHO; i++) {
        printf("%d  ", i);
        for (int j = 0; j < TAMANHO; j++) {
            printf("%c ", tabuleiro[i][j]);
        }
        printf("\n");
    }
}

// Função para posicionar navios automaticamente
void posicionarNavios(char tabuleiro[TAMANHO][TAMANHO]) {
    srand(time(NULL));
    int naviosPosicionados = 0;
    
    while (naviosPosicionados < NAVIOS) {
        int linha = rand() % TAMANHO;
        int coluna = rand() % TAMANHO;
        
        if (tabuleiro[linha][coluna] == '~') {
            tabuleiro[linha][coluna] = 'N'; // 'N' representa navio
            naviosPosicionados++;
        }
    }
}

// Função para verificar se a posição é válida
int posicaoValida(int linha, int coluna) {
    return (linha >= 0 && linha < TAMANHO && coluna >= 0 && coluna < TAMANHO);
}

// Função para realizar um tiro
int realizarTiro(char tabuleiro[TAMANHO][TAMANHO], char tabuleiroTiros[TAMANHO][TAMANHO], int linha, int coluna) {
    if (!posicaoValida(linha, coluna)) {
        printf("Posição inválida! Tente novamente.\n");
        return 0;
    }
    
    if (tabuleiroTiros[linha][coluna] != '~') {
        printf("Você já atirou nesta posição! Tente novamente.\n");
        return 0;
    }
    
    if (tabuleiro[linha][coluna] == 'N') {
        tabuleiroTiros[linha][coluna] = 'X'; // 'X' representa acerto
        printf("ACERTOU! Você afundou um navio!\n");
        return 1;
    } else {
        tabuleiroTiros[linha][coluna] = 'O'; // 'O' representa água
        printf("Água! Tente novamente.\n");
        return 0;
    }
}

// Função para contar navios restantes
int contarNaviosRestantes(char tabuleiro[TAMANHO][TAMANHO], char tabuleiroTiros[TAMANHO][TAMANHO]) {
    int naviosRestantes = 0;
    for (int i = 0; i < TAMANHO; i++) {
        for (int j = 0; j < TAMANHO; j++) {
            if (tabuleiro[i][j] == 'N' && tabuleiroTiros[i][j] != 'X') {
                naviosRestantes++;
            }
        }
    }
    return naviosRestantes;
}

int main() {
    char tabuleiro[TAMANHO][TAMANHO];
    char tabuleiroTiros[TAMANHO][TAMANHO];
    int linha, coluna;
    int tentativas = 0;
    int maxTentativas = 30;
    
    printf("=== BATALHA NAVAL ===\n");
    printf("Bem-vindo ao jogo de Batalha Naval!\n");
    printf("Você tem %d tentativas para afundar %d navios.\n", maxTentativas, NAVIOS);
    printf("Legenda: ~ = Água, O = Tiro na água, X = Navio afundado\n\n");
    
    // Inicializar tabuleiros
    inicializarTabuleiro(tabuleiro);
    inicializarTabuleiro(tabuleiroTiros);
    
    // Posicionar navios
    posicionarNavios(tabuleiro);
    
    printf("Navios posicionados! O jogo começou!\n");
    
    // Loop principal do jogo
    while (tentativas < maxTentativas) {
        printf("\n--- Tentativa %d de %d ---\n", tentativas + 1, maxTentativas);
        imprimirTabuleiro(tabuleiroTiros);
        
        printf("\nDigite a linha (0-%d): ", TAMANHO - 1);
        scanf("%d", &linha);
        printf("Digite a coluna (0-%d): ", TAMANHO - 1);
        scanf("%d", &coluna);
        
        if (realizarTiro(tabuleiro, tabuleiroTiros, linha, coluna)) {
            tentativas++;
        }
        
        int naviosRestantes = contarNaviosRestantes(tabuleiro, tabuleiroTiros);
        
        if (naviosRestantes == 0) {
            printf("\n🎉 PARABÉNS! Você afundou todos os navios!\n");
            printf("Você venceu em %d tentativas!\n", tentativas);
            break;
        } else {
            printf("Navios restantes: %d\n", naviosRestantes);
        }
        
        tentativas++;
    }
    
    if (tentativas >= maxTentativas) {
        printf("\n💥 Fim de jogo! Você esgotou suas tentativas.\n");
        printf("Navios restantes: %d\n", contarNaviosRestantes(tabuleiro, tabuleiroTiros));
    }
    
    printf("\nTabuleiro final:\n");
    imprimirTabuleiro(tabuleiroTiros);
    
    return 0;
}
