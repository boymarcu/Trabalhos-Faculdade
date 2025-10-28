#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h> // Para memcpy e memset

// --- Configurações do Jogo ---
#define LARGURA_CAMPO 12 // 10 de jogo + 2 de parede
#define ALTURA_CAMPO  22 // 20 de jogo + 2 de parede (1 topo, 1 fundo)

// --- Variáveis Globais ---
// O campo de jogo: 0 = Vazio, 1 = Parede, 2 = Peça Travada
int campo[ALTURA_CAMPO][LARGURA_CAMPO];

// As 7 peças do Tetris (Tetrominoes). Apenas uma rotação definida.
// Vamos rotacioná-las usando código.
const int TETROMINOES[7][4][4] = {
    // I
    {{0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    // O
    {{0, 0, 0, 0}, {0, 1, 1, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}},
    // T
    {{0, 0, 0, 0}, {0, 1, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}},
    // J
    {{0, 0, 0, 0}, {1, 0, 0, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}},
    // L
    {{0, 0, 0, 0}, {0, 0, 1, 0}, {1, 1, 1, 0}, {0, 0, 0, 0}},
    // S
    {{0, 0, 0, 0}, {0, 1, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}},
    // Z
    {{0, 0, 0, 0}, {1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}}
};

// Peça atual
int peca_atual[4][4];
int peca_x; // Posição X da peça (canto superior esquerdo)
int peca_y; // Posição Y da peça (canto superior esquerdo)
int score = 0;

// --- Funções Auxiliares ---

void limpar_tela() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Prepara o campo de jogo com paredes
void inicializar_campo() {
    for (int y = 0; y < ALTURA_CAMPO; y++) {
        for (int x = 0; x < LARGURA_CAMPO; x++) {
            if (x == 0 || x == LARGURA_CAMPO - 1 || y == ALTURA_CAMPO - 1) {
                campo[y][x] = 1; // Parede
            } else {
                campo[y][x] = 0; // Vazio
            }
        }
    }
}

// Desenha o estado atual do jogo
void desenhar_campo() {
    limpar_tela();
    printf("--- MINI TETRIS (Turnos) ---\n");
    printf("Score: %d\n", score);

    for (int y = 0; y < ALTURA_CAMPO; y++) {
        for (int x = 0; x < LARGURA_CAMPO; x++) {
            // Verifica se a coordenada (x, y) faz parte da peça ATIVA
            int eh_peca_ativa = 0;
            for (int py = 0; py < 4; py++) {
                for (int px = 0; px < 4; px++) {
                    if (peca_atual[py][px] == 1) {
                        if (peca_y + py == y && peca_x + px == x) {
                            eh_peca_ativa = 1;
                        }
                    }
                }
            }

            if (eh_peca_ativa) {
                printf("@ "); // Peça ativa
            } else if (campo[y][x] == 1) {
                printf("# "); // Parede
            } else if (campo[y][x] == 2) {
                printf("X "); // Peça travada
            } else {
                printf(". "); // Vazio
            }
        }
        printf("\n");
    }
    printf("Comandos: [a] Esquerda [d] Direita [r] Rotacionar [s] Descer\n");
    printf("Comando: ");
}

// Sorteia uma nova peça e a coloca no topo
void gerar_nova_peca() {
    int tipo_peca = rand() % 7;
    // Copia a forma da peça para a peça atual
    memcpy(peca_atual, TETROMINOES[tipo_peca], sizeof(int) * 16);

    // Posição inicial (centro do topo)
    peca_x = (LARGURA_CAMPO / 2) - 2;
    peca_y = 0; // Começa logo abaixo do topo
}

// *** A FUNÇÃO MAIS IMPORTANTE ***
// Verifica se a peça em uma dada posição (px, py) colide com algo
int verificar_colisao(int px, int py, int peca[4][4]) {
    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            // Se esta parte da peça existe (não é 0)
            if (peca[y][x] == 1) {
                // Se a posição dela no campo (px+x, py+y) NÃO ESTÁ VAZIA (0)
                if (campo[py + y][px + x] != 0) {
                    return 1; // Colisão!
                }
            }
        }
    }
    return 0; // Sem colisão
}

// Gira a peça 90 graus
void rotacionar_peca() {
    int temp_peca[4][4];

    // Lógica de rotação de matriz
    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            temp_peca[x][3 - y] = peca_atual[y][x];
        }
    }

    // Verifica se a peça rotacionada colide
    if (!verificar_colisao(peca_x, peca_y, temp_peca)) {
        // Se não colidir, aplica a rotação
        memcpy(peca_atual, temp_peca, sizeof(int) * 16);
    }
}

// "Cola" a peça atual no campo de jogo (quando ela não pode mais descer)
void travar_peca() {
    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 4; x++) {
            if (peca_atual[y][x] == 1) {
                campo[peca_y + y][peca_x + x] = 2; // Marca como peça travada
            }
        }
    }
}

// Verifica se alguma linha está completa
void verificar_linhas() {
    // Itera de baixo para cima (sem contar a parede do chão)
    for (int y = ALTURA_CAMPO - 2; y > 0; y--) {
        int linha_completa = 1;

        // Verifica a linha (sem contar as paredes laterais)
        for (int x = 1; x < LARGURA_CAMPO - 1; x++) {
            if (campo[y][x] == 0) {
                linha_completa = 0; // Achou um espaço vazio
                break;
            }
        }

        if (linha_completa) {
            score++;
            // "Puxa" todas as linhas de cima para baixo
            for (int k = y; k > 1; k--) {
                for (int x = 1; x < LARGURA_CAMPO - 1; x++) {
                    campo[k][x] = campo[k - 1][x];
                }
            }
            // Limpa a linha do topo
            for (int x = 1; x < LARGURA_CAMPO - 1; x++) {
                campo[1][x] = 0;
            }
            y++; // Para verificar a mesma linha novamente (que agora tem o conteúdo da de cima)
        }
    }
}

// --- Função Principal ---

int main() {
    srand(time(NULL));
    inicializar_campo();
    gerar_nova_peca();
    int game_over = 0;

    while (!game_over) {
        desenhar_campo();

        char comando;
        scanf(" %c", &comando); // O espaço antes de %c ignora o 'Enter' anterior

        switch (comando) {
            case 'a': // Esquerda
            case 'A':
                if (!verificar_colisao(peca_x - 1, peca_y, peca_atual)) {
                    peca_x--;
                }
                break;

            case 'd': // Direita
            case 'D':
                if (!verificar_colisao(peca_x + 1, peca_y, peca_atual)) {
                    peca_x++;
                }
                break;

            case 'r': // Rotacionar
            case 'R':
                rotacionar_peca();
                break;

            case 's': // Descer (A "Gravidade" do nosso jogo)
            case 'S':
                // 1. Tenta descer
                if (!verificar_colisao(peca_x, peca_y + 1, peca_atual)) {
                    peca_y++;
                } else {
                    // 2. Se não puder descer, trava a peça
                    travar_peca();
                    // 3. Verifica se limpou linhas
                    verificar_linhas();
                    // 4. Gera uma nova peça
                    gerar_nova_peca();

                    // 5. Verifica "Game Over"
                    // Se a nova peça já colidir ao ser criada, o jogo acabou.
                    if (verificar_colisao(peca_x, peca_y, peca_atual)) {
                        game_over = 1;
                    }
                }
                break;

            default:
                // Se o usuário digitar algo inválido, o jogo apenas "passa o turno"
                // (no nosso caso, não faz nada e espera o próximo comando)
                break;
        }
    }

    limpar_tela();
    printf("\n\n=== GAME OVER ===\n");
    printf("Score Final: %d\n", score);
    printf("Obrigado por jogar!\n\n");

    return 0;
}