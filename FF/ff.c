#include <stdio.h>
#include <stdlib.h>
#include <time.h> // Para aleatoriedade
#include <math.h> // Para calcular distância

// --- Configurações do Jogo ---
#define TAMANHO_MAPA 10

// --- Variáveis Globais (simplifica para iniciantes) ---
char mapa[TAMANHO_MAPA][TAMANHO_MAPA];

// Posição do Jogador
int jogador_x = 1;
int jogador_y = 1;
int saude_jogador = 100;
int jogador_tem_arma = 0; // 0 = Não, 1 = Sim

// Posição da IA (Inimigo)
int ia_x = 8;
int ia_y = 8;
int saude_ia = 100;
int ia_tem_arma = 0; // 0 = Não, 1 = Sim

// --- Funções do Jogo ---

// Limpa a tela (funciona na maioria dos terminais)
void limpar_tela() {
#ifdef _WIN32
    system("cls"); // Comando para Windows
#else
    system("clear"); // Comando para Linux/Mac
#endif
}

// Prepara o mapa inicial
void inicializar_mapa() {
    for (int y = 0; y < TAMANHO_MAPA; y++) {
        for (int x = 0; x < TAMANHO_MAPA; x++) {
            // Desenha as bordas
            if (y == 0 || y == TAMANHO_MAPA - 1 || x == 0 || x == TAMANHO_MAPA - 1) {
                mapa[y][x] = '#';
            } else {
                mapa[y][x] = '.'; // Espaço vazio
            }
        }
    }

    // Posiciona os itens
    mapa[5][5] = 'G'; // Arma
    mapa[3][7] = 'H'; // Kit de Saúde
    mapa[7][2] = 'G'; // Outra arma

    // Posiciona o jogador e a IA
    mapa[jogador_y][jogador_x] = '@';
    mapa[ia_y][ia_x] = 'I';
}

// Mostra o mapa e o status
void mostrar_mapa_e_status() {
    limpar_tela();
    printf("=== MINI BATTLE ROYALE (Simplorio) ===\n\n");

    for (int y = 0; y < TAMANHO_MAPA; y++) {
        for (int x = 0; x < TAMANHO_MAPA; x++) {
            printf("%c ", mapa[y][x]);
        }
        printf("\n");
    }

    printf("\n--- STATUS ---\n");
    printf("Sua Saude: %d\n", saude_jogador);
    printf("Arma: %s\n", (jogador_tem_arma == 1) ? "Sim" : "Nao");
    printf("\nSaude Inimigo: %d\n", saude_ia);
    printf("----------------\n");
    printf("Use W, A, S, D para mover. Use F para Atirar.\n");
    printf("Comando: ");
}

// Verifica se o jogador está adjacente à IA
int esta_perto_da_ia() {
    // abs() calcula o valor absoluto (distância)
    int dist_x = abs(jogador_x - ia_x);
    int dist_y = abs(jogador_y - ia_y);

    // Se estiver em um quadrado 3x3 (adjacente ou na diagonal)
    if (dist_x <= 1 && dist_y <= 1) {
        return 1;
    }
    return 0;
}

// Lógica de combate (simplificada)
void atirar(int quem_atira) { // 0 = Jogador, 1 = IA
    int chance_acertar = 70; // 70% de chance
    int dano = 25;

    if (rand() % 100 < chance_acertar) {
        // Acertou!
        if (quem_atira == JOGADOR) {
            saude_ia -= dano;
            printf("\nVOCE ACERTOU A IA! (Dano: %d)\n", dano);
        } else {
            saude_jogador -= dano;
            printf("\nA IA ACERTOU VOCE! (Dano: %d)\n", dano);
        }
    } else {
        // Errou!
        if (quem_atira == JOGADOR) {
            printf("\nVOCE ERROU O TIRO!\n");
        } else {
            printf("\nA IA ERROU O TIRO!\n");
        }
    }
    // Pausa rápida para o jogador ler
    printf("Pressione Enter para continuar...");
    getchar(); // Limpa o buffer
    getchar(); // Espera o Enter
}

// Lógica de movimento do jogador
void turno_jogador() {
    char escolha;
    scanf(" %c", &escolha); // O espaço antes de %c é importante!

    int novo_x = jogador_x;
    int novo_y = jogador_y;

    if (escolha == 'w' || escolha == 'W') novo_y--;
    if (escolha == 's' || escolha == 'S') novo_y++;
    if (escolha == 'a' || escolha == 'A') novo_x--;
    if (escolha == 'd' || escolha == 'D') novo_x++;

    if (escolha == 'f' || escolha == 'F') {
        if (jogador_tem_arma) {
            if (esta_perto_da_ia()) {
                atirar(JOGADOR);
            } else {
                printf("\nVoce atirou no ar... O inimigo esta longe.\n");
                printf("Pressione Enter para continuar...");
                getchar(); getchar();
            }
        } else {
            printf("\nVoce nao tem arma! Encontre 'G'.\n");
            printf("Pressione Enter para continuar...");
            getchar(); getchar();
        }
        return; // Termina o turno após atirar (ou tentar)
    }

    // --- Lógica de Movimento e Colisão ---

    // 1. Checar se pode mover (não é parede '#')
    if (mapa[novo_y][novo_x] != '#') {
        // 2. Apagar a posição antiga
        mapa[jogador_y][jogador_x] = '.';

        // 3. Checar o que tem na nova posição
        if (mapa[novo_y][novo_x] == 'G') {
            jogador_tem_arma = 1;
            printf("\nVoce pegou uma ARMA!\n");
        }
        else if (mapa[novo_y][novo_x] == 'H') {
            saude_jogador += 25;
            if (saude_jogador > 100) saude_jogador = 100;
            printf("\nVoce pegou SAUDE! (+25)\n");
        }
        else if (mapa[novo_y][novo_x] == 'I') {
            // Bateu na IA, não se move
            novo_x = jogador_x;
            novo_y = jogador_y;
        }

        // 4. Atualizar para a nova posição
        jogador_x = novo_x;
        jogador_y = novo_y;
        mapa[jogador_y][jogador_x] = '@';
    }
}

// Lógica de movimento e ação da IA (Inimigo)
void turno_ia() {
    // IA "Heat-Seeking" (persegue o jogador)

    // Se a IA está perto e tem arma, ela atira
    if (ia_tem_arma && esta_perto_da_ia()) {
        atirar(IA);
        return; // Termina o turno
    }

    // Se não, ela se move
    int novo_x = ia_x;
    int novo_y = ia_y;

    if (ia_x < jogador_x) novo_x++;
    else if (ia_x > jogador_x) novo_x--;
    else if (ia_y < jogador_y) novo_y++;
    else if (ia_y > jogador_y) novo_y--;

    // 1. Checar se pode mover (não é parede ou jogador)
    if (mapa[novo_y][novo_x] != '#' && mapa[novo_y][novo_x] != '@') {
        // 2. Apagar a posição antiga
        mapa[ia_y][ia_x] = '.';

        // 3. Checar o que tem na nova posição
        if (mapa[novo_y][novo_x] == 'G') {
            ia_tem_arma = 1;
        }
        else if (mapa[novo_y][novo_x] == 'H') {
            saude_ia += 25;
            if (saude_ia > 100) saude_ia = 100;
        }

        // 4. Atualizar para a nova posição
        ia_x = novo_x;
        ia_y = novo_y;
        mapa[ia_y][ia_x] = 'I';
    }
}


// --- Função Principal ---

int main() {
    // Inicializa o gerador de números aleatórios
    srand(time(NULL));

    inicializar_mapa();

    // Loop principal do jogo
    while (1) {
        mostrar_mapa_e_status();
        turno_jogador();

        // Checar se a IA morreu
        if (saude_ia <= 0) {
            limpar_tela();
            printf("\n\n*** PARABENS! VOCE VENCEU! ***\n\n");
            break;
        }

        turno_ia();

        // Checar se o Jogador morreu
        if (saude_jogador <= 0) {
            limpar_tela();
            printf("\n\n*** VOCE FOI DERROTADO! ***\n\n");
            break;
        }
    }

    return 0;
}