#include <stdio.h>
#include <stdlib.h>
#include <time.h> // Para números aleatórios (dados)

// --- Configuração do Jogo ---
#define NUM_TERRITORIOS 3
#define JOGADOR 0
#define IA 1

// --- Variáveis Globais (para simplificar) ---
// Usamos arrays para guardar o estado do jogo
char NOME_TERRITORIO[NUM_TERRITORIOS][20] = {"Territorio A", "Territorio B", "Territorio C"};
int  DONO_TERRITORIO[NUM_TERRITORIOS];  // 0 para Jogador, 1 para IA
int  EXERCITOS[NUM_TERRITORIOS];      // Quantidade de exércitos

// --- Funções Auxiliares ---

// Função para rolar um dado de 6 lados
int rolar_dado() {
    return (rand() % 6) + 1;
}

// Função para ordenar os dados do maior para o menor (necessário para o combate)
// Esta é uma função de comparação usada pela função qsort()
int comparar_desc(const void *a, const void *b) {
    return (*(int*)b - *(int*)a);
}

// Mostra o estado atual do mapa
void mostrar_mapa() {
    printf("\n--- ESTADO ATUAL DO MAPA ---\n");
    for (int i = 0; i < NUM_TERRITORIOS; i++) {
        printf("  %s: ", NOME_TERRITORIO[i]);
        if (DONO_TERRITORIO[i] == JOGADOR) {
            printf("[JOGADOR]");
        } else {
            printf("[IA]");
        }
        printf(" com %d exercitos.\n", EXERCITOS[i]);
    }
    printf("----------------------------\n");
}

// Verifica se dois territórios são vizinhos
int eh_adjacente(int terr1_idx, int terr2_idx) {
    // Mapa simples: A(0) <-> B(1) <-> C(2)
    if (abs(terr1_idx - terr2_idx) == 1) {
        return 1; // Verdadeiro
    }
    return 0; // Falso
}

// Verifica se um jogador venceu (controla todos os territórios)
int verificar_vitoria(int jogador_id) {
    for (int i = 0; i < NUM_TERRITORIOS; i++) {
        if (DONO_TERRITORIO[i] != jogador_id) {
            return 0; // Ainda não venceu
        }
    }
    return 1; // Venceu!
}

// --- Funções de Combate ---

void resolver_combate(int atacante_idx, int defensor_idx) {
    int dono_atacante = DONO_TERRITORIO[atacante_idx];
    
    // 1. Determinar quantos dados cada um vai rolar
    int dados_ataque = 0;
    if (EXERCITOS[atacante_idx] > 3) {
        dados_ataque = 3;
    } else if (EXERCITOS[atacante_idx] > 2) {
        dados_ataque = 2;
    } else {
        dados_ataque = 1; // Precisa ter pelo menos 2 exércitos para atacar (1 fica)
    }

    int dados_defesa = 0;
    if (EXERCITOS[defensor_idx] >= 2) {
        dados_defesa = 2;
    } else {
        dados_defesa = 1;
    }

    printf("Combate: %s (%d exercitos) ataca %s (%d exercitos)!\n",
           NOME_TERRITORIO[atacante_idx], EXERCITOS[atacante_idx],
           NOME_TERRITORIO[defensor_idx], EXERCITOS[defensor_idx]);
    printf("Atacante rola %d dados. Defensor rola %d dados.\n", dados_ataque, dados_defesa);

    // 2. Rolar e ordenar os dados
    int rolagens_ataque[3] = {0, 0, 0};
    int rolagens_defesa[2] = {0, 0};

    for (int i = 0; i < dados_ataque; i++) {
        rolagens_ataque[i] = rolar_dado();
    }
    for (int i = 0; i < dados_defesa; i++) {
        rolagens_defesa[i] = rolar_dado();
    }

    // Ordena do maior para o menor
    qsort(rolagens_ataque, dados_ataque, sizeof(int), comparar_desc);
    qsort(rolagens_defesa, dados_defesa, sizeof(int), comparar_desc);

    // 3. Comparar os dados e remover exércitos
    int dados_a_comparar = (dados_ataque < dados_defesa) ? dados_ataque : dados_defesa;
    int perdas_ataque = 0;
    int perdas_defesa = 0;

    for (int i = 0; i < dados_a_comparar; i++) {
        printf("  Comparando: Ataque (%d) vs Defesa (%d)\n", rolagens_ataque[i], rolagens_defesa[i]);
        if (rolagens_ataque[i] > rolagens_defesa[i]) {
            perdas_defesa++; // Defensor perde
        } else {
            perdas_ataque++; // Atacante perde (defensor vence empates)
        }
    }

    EXERCITOS[atacante_idx] -= perdas_ataque;
    EXERCITOS[defensor_idx] -= perdas_defesa;

    printf("Resultado: Atacante perdeu %d exercitos. Defensor perdeu %d exercitos.\n",
           perdas_ataque, perdas_defesa);

    // 4. Verificar conquista
    if (EXERCITOS[defensor_idx] <= 0) {
        printf("\n*** %s CONQUISTOU %s! ***\n", NOME_TERRITORIO[atacante_idx], NOME_TERRITORIO[defensor_idx]);
        DONO_TERRITORIO[defensor_idx] = dono_atacante;

        // Move os exércitos (regra simplificada: move 1 exército para ocupar)
        EXERCITOS[defensor_idx] = 1;
        EXERCITOS[atacante_idx]--;
    }
}


// --- Funções de Turno ---

void turno_jogador() {
    int escolha;
    
    // 1. Fase de Reforço (simplificada: ganha 3 exércitos)
    int reforcos = 3;
    printf("\n--- TURNO DO JOGADOR ---\n");
    mostrar_mapa();
    
    while (reforcos > 0) {
        printf("Voce tem %d reforcos. Onde deseja posicionar 1 exercito? (0=A, 1=B, 2=C): ", reforcos);
        scanf("%d", &escolha);

        if (escolha < 0 || escolha >= NUM_TERRITORIOS) {
            printf("Escolha invalida.\n");
        } else if (DONO_TERRITORIO[escolha] != JOGADOR) {
            printf("Voce nao controla esse territorio!\n");
        } else {
            EXERCITOS[escolha]++;
            reforcos--;
            printf("Exercito adicionado a %s.\n", NOME_TERRITORIO[escolha]);
        }
    }
    
    mostrar_mapa();

    // 2. Fase de Ataque
    while (1) {
        printf("Deseja atacar? (1=Sim, 0=Nao): ");
        scanf("%d", &escolha);
        if (escolha == 0) {
            break;
        }

        int terr_ataque, terr_defesa;
        printf("Atacar DE (0, 1 ou 2): ");
        scanf("%d", &terr_ataque);
        printf("Atacar PARA (0, 1 ou 2): ");
        scanf("%d", &terr_defesa);

        // Validar ataque
        if (terr_ataque < 0 || terr_ataque >= NUM_TERRITORIOS ||
            terr_defesa < 0 || terr_defesa >= NUM_TERRITORIOS) {
            printf("Indices invalidos.\n");
        } else if (DONO_TERRITORIO[terr_ataque] != JOGADOR) {
            printf("Voce nao controla o territorio de ataque!\n");
        } else if (DONO_TERRITORIO[terr_defesa] == JOGADOR) {
            printf("Voce nao pode atacar seus proprios territorios!\n");
        } else if (EXERCITOS[terr_ataque] < 2) {
            printf("Voce precisa de pelo menos 2 exercitos para atacar!\n");
        } else if (!eh_adjacente(terr_ataque, terr_defesa)) {
            printf("Esses territorios nao sao vizinhos!\n");
        } else {
            // Se tudo estiver OK, resolve o combate
            resolver_combate(terr_ataque, terr_defesa);
            mostrar_mapa();
            
            // Se o atacante não puder mais atacar desse território
            if (EXERCITOS[terr_ataque] < 2) {
                printf("%s nao tem mais exercitos suficientes para continuar atacando.\n", NOME_TERRITORIO[terr_ataque]);
            }
        }
    }
}

// IA (Inteligência Artificial) "Burra"
void turno_ia() {
    printf("\n--- TURNO DA IA ---\n");

    // 1. Reforço: Coloca todos os 3 reforços no território que tiver mais exércitos
    int reforcos = 3;
    int maior_idx = -1;
    int max_exercitos = -1;

    for (int i = 0; i < NUM_TERRITORIOS; i++) {
        if (DONO_TERRITORIO[i] == IA && EXERCITOS[i] > max_exercitos) {
            max_exercitos = EXERCITOS[i];
            maior_idx = i;
        }
    }
    
    if (maior_idx != -1) { // Se a IA ainda tiver territórios
        EXERCITOS[maior_idx] += reforcos;
        printf("IA adicionou %d reforcos em %s.\n", reforcos, NOME_TERRITORIO[maior_idx]);
    }

    // 2. Ataque: Procura o primeiro ataque válido possível e o faz.
    // (IA simples: só ataca se tiver mais de 4 exércitos)
    for (int i = 0; i < NUM_TERRITORIOS; i++) {
        if (DONO_TERRITORIO[i] == IA && EXERCITOS[i] > 4) {
            // Tenta atacar um vizinho
            for (int j = 0; j < NUM_TERRITORIOS; j++) {
                if (DONO_TERRITORIO[j] == JOGADOR && eh_adjacente(i, j)) {
                    printf("IA decidiu atacar!\n");
                    resolver_combate(i, j); // Ataca o primeiro vizinho que encontrar
                    mostrar_mapa();
                    return; // Termina o turno após um ataque
                }
            }
        }
    }
    
    printf("IA decidiu nao atacar.\n");
}


// --- Função Principal ---

int main() {
    // Inicializa o gerador de números aleatórios
    srand(time(NULL));

    // --- Configuração Inicial do Jogo ---
    // Jogador começa com A, IA começa com B e C
    DONO_TERRITORIO[0] = JOGADOR;
    EXERCITOS[0] = 5;

    DONO_TERRITORIO[1] = IA;
    EXERCITOS[1] = 3;

    DONO_TERRITORIO[2] = IA;
    EXERCITOS[2] = 3;

    printf("=== BEM-VINDO AO MINI-WAR EM C ===\n");
    printf("Seu objetivo: Conquistar os territorios A, B e C.\n");

    // --- Loop Principal do Jogo ---
    while (1) {
        turno_jogador();
        
        // Verificar se o jogador venceu
        if (verificar_vitoria(JOGADOR)) {
            printf("\nPARABENS! Voce conquistou o mundo!\n");
            break;
        }

        turno_ia();
        
        // Verificar se a IA venceu
        if (verificar_vitoria(IA)) {
            printf("\nA IA DOMINOU O MUNDO! Voce perdeu.\n");
            break;
        }
    }

    return 0;
}