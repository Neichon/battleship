#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constantes para o tamanho do tabuleiro e das matrizes de habilidade
#define BOARD_SIZE 10
#define SKILL_SIZE 5

// Matriz do tabuleiro: 0 para água, 3 para navio, 5 para área afetada pela habilidade
int board[BOARD_SIZE][BOARD_SIZE];

// Matrizes de efeito das habilidades: 0 para não afetado, 3 para afetado
int cone[SKILL_SIZE][SKILL_SIZE];
int cross[SKILL_SIZE][SKILL_SIZE];
int octahedron[SKILL_SIZE][SKILL_SIZE];

/**
 * Função para inicializar as matrizes de efeito das habilidades.
 * Utiliza loops aninhados e condicionais para definir os padrões de efeito.
 * - Cone: Forma um cone apontando para baixo, com ápice no topo (linha 0) e expandindo para baixo.
 * - Cross: Forma uma cruz, afetando a linha central e a coluna central.
 * - Octahedron: Forma um losango, afetando posições com distância de Manhattan <= 1 do centro.
 */
void initialize_skills() {
    // Inicializar todas as matrizes com 0
    memset(cone, 0, sizeof(cone));
    memset(cross, 0, sizeof(cross));
    memset(octahedron, 0, sizeof(octahedron));

    // Construir a matriz do Cone usando loops aninhados e condicionais
    // O cone aponta para baixo: ápice na linha 0, centro, expandindo até a linha 2
    for (int i = 0; i < SKILL_SIZE; i++) {
        for (int j = 0; j < SKILL_SIZE; j++) {
            // Condicional: afeta se i <= 2 e j estiver entre 2-i e 2+i (triângulo expandindo para baixo)
            if (i <= 2 && j >= (2 - i) && j <= (2 + i)) {
                cone[i][j] = 3;  // 3 indica afetado
            }
        }
    }

    // Construir a matriz da Cross usando loops aninhados e condicionais
    // A cross afeta toda a linha central (i=2) e coluna central (j=2)
    for (int i = 0; i < SKILL_SIZE; i++) {
        for (int j = 0; j < SKILL_SIZE; j++) {
            // Condicional: afeta se for a linha ou coluna central
            if (i == 2 || j == 2) {
                cross[i][j] = 3;  // 3 indica afetado
            }
        }
    }

    // Construir a matriz do Octahedron usando loops aninhados e condicionais
    // O octahedron afeta posições com distância de Manhattan <= 1 do centro (2,2)
    for (int i = 0; i < SKILL_SIZE; i++) {
        for (int j = 0; j < SKILL_SIZE; j++) {
            // Condicional: afeta se a soma das distâncias absolutas do centro <= 1
            if (abs(i - 2) + abs(j - 2) <= 1) {
                octahedron[i][j] = 3;  // 3 indica afetado
            }
        }
    }
}

/**
 * Função para inicializar o tabuleiro com água e posicionar navios.
 * Navios são posicionados de forma hardcoded para simplificação.
 */
void initialize_board() {
    // Inicializar todo o tabuleiro com 0 (água)
    memset(board, 0, sizeof(board));

    // Posicionar navios hardcoded (exemplo simples: alguns navios em posições fixas)
    // Navio horizontal de tamanho 3 na linha 1, colunas 0-2
    board[1][0] = 3;
    board[1][1] = 3;
    board[1][2] = 3;

    // Navio vertical de tamanho 2 na coluna 5, linhas 3-4
    board[3][5] = 3;
    board[4][5] = 3;

    // Navio horizontal de tamanho 4 na linha 7, colunas 2-5
    board[7][2] = 3;
    board[7][3] = 3;
    board[7][4] = 3;
    board[7][5] = 3;
}

/**
 * Função para aplicar uma habilidade no tabuleiro a partir de um ponto de origem (x, y).
 * Utiliza loops aninhados e condicionais para sobrepor a matriz de habilidade no tabuleiro.
 * - x, y: coordenadas do centro da habilidade no tabuleiro (0-based).
 * - skill: matriz da habilidade a ser aplicada.
 * Validação de limites simplificada: apenas verifica se as coordenadas estão dentro do tabuleiro.
 */
void apply_skill(int skill[SKILL_SIZE][SKILL_SIZE], int x, int y) {
    // Loop aninhado para percorrer a matriz da habilidade
    for (int i = 0; i < SKILL_SIZE; i++) {
        for (int j = 0; j < SKILL_SIZE; j++) {
            // Condicional: apenas processa se a posição da habilidade estiver afetada (3)
            if (skill[i][j] == 3) {
                // Calcular a posição correspondente no tabuleiro (centro da habilidade em (2,2))
                int bx = x + (i - 2);
                int by = y + (j - 2);
                // Condicional: validar limites simplificada (apenas se dentro do tabuleiro)
                if (bx >= 0 && bx < BOARD_SIZE && by >= 0 && by < BOARD_SIZE) {
                    // Marcar a área afetada com 5 (sobrepõe navios ou água)
                    board[bx][by] = 5;
                }
            }
        }
    }
}

/**
 * Função para imprimir o tabuleiro no console.
 * Utiliza loops aninhados para percorrer e exibir cada célula.
 */
void print_board() {
    printf("Tabuleiro Atual:\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

/**
 * Função principal: inicializa tudo, aplica habilidades hardcoded e exibe o tabuleiro.
 */
int main() {
    // Inicializar as matrizes de habilidades
    initialize_skills();

    // Inicializar o tabuleiro com água e navios
    initialize_board();

    // Exibir o tabuleiro inicial
    printf("Tabuleiro Inicial (com navios):\n");
    print_board();

    // Aplicar habilidades em posições hardcoded (sem input do usuário)
    // Cone no centro (3,3)
    apply_skill(cone, 3, 3);
    // Cross no canto inferior direito (7,7)
    apply_skill(cross, 7, 7);
    // Octahedron no topo esquerdo (1,1)
    apply_skill(octahedron, 1, 1);

    // Exibir o tabuleiro final com áreas de efeito
    printf("Tabuleiro com Áreas de Efeito das Habilidades:\n");
    print_board();

    return 0;
}
