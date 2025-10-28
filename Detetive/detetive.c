#include <stdio.h>
#include <stdlib.h>
#include <time.h> // Para sortear o mistério

// --- Configuração das Opções ---
#define NUM_OPCOES 4

// --- Listas de Evidências ---
// Usamos "ponteiros de char" (char*), que é como C lida com "strings" (textos)
const char* SUSPEITOS[NUM_OPCOES] = {
    "Coronel Mostarda",
    "Dona Branca",
    "Professor Black",
    "Sra. Peacock"
};

const char* ARMAS[NUM_OPCOES] = {
    "Cano de Chumbo",
    "Corda",
    "Faca",
    "Chave Inglesa"
};

const char* LOCAIS[NUM_OPCOES] = {
    "Biblioteca",
    "Cozinha",
    "Sala de Jantar",
    "Sala de Estar"
};

// --- Variáveis Globais para a Solução ---
int solucao_suspeito;
int solucao_arma;
int solucao_local;


// --- Funções do Jogo ---

// Função que sorteia a solução do crime no início
void preparar_misterio() {
    // Semeia o gerador aleatório com o tempo atual
    srand(time(NULL));

    // Sorteia um índice (0 a 3) para cada categoria
    solucao_suspeito = rand() % NUM_OPCOES;
    solucao_arma = rand() % NUM_OPCOES;
    solucao_local = rand() % NUM_OPCOES;
    
    /*
    // Dica: Descomente as linhas abaixo se quiser "trapacear" e ver a resposta
    printf("--- (DEBUG) A SOLUCAO EH: ---\n");
    printf("Quem: %s\n", SUSPEITOS[solucao_suspeito]);
    printf("Arma: %s\n", ARMAS[solucao_arma]);
    printf("Onde: %s\n", LOCAIS[solucao_local]);
    printf("------------------------------\n\n");
    */
}

// Mostra todas as opções disponíveis para o jogador
void mostrar_opcoes() {
    printf("\n--- OPCOES DISPONIVEIS ---\n");
    
    printf("Suspeitos:\n");
    for (int i = 0; i < NUM_OPCOES; i++) {
        printf("  %d: %s\n", i, SUSPEITOS[i]);
    }

    printf("Armas:\n");
    for (int i = 0; i < NUM_OPCOES; i++) {
        printf("  %d: %s\n", i, ARMAS[i]);
    }

    printf("Locais:\n");
    for (int i = 0; i < NUM_OPCOES; i++) {
        printf("  %d: %s\n", i, LOCAIS[i]);
    }
}

// --- Função Principal ---

int main() {
    // 1. Prepara o mistério
    preparar_misterio();

    printf("=== BEM-VINDO AO MINI-DETETIVE ===\n");
    printf("Um crime foi cometido! Voce deve adivinhar:\n");
    printf("QUEM cometeu, qual ARMA usou e em qual LOCAL.\n");

    int tentativas = 0;
    int acertou_tudo = 0; // 0 = Falso, 1 = Verdadeiro

    // 2. Loop principal do jogo
    while (acertou_tudo == 0) {
        tentativas++;
        printf("\n--- Tentativa #%d ---\n", tentativas);

        // Mostra as opções para o jogador
        mostrar_opcoes();

        // 3. Pede os palpites do jogador
        int palp_suspeito, palp_arma, palp_local;

        printf("\nQual o seu palpite?\n");
        printf("Digite o numero (0-3) do Suspeito: ");
        scanf("%d", &palp_suspeito);

        printf("Digite o numero (0-3) da Arma: ");
        scanf("%d", &palp_arma);

        printf("Digite o numero (0-3) do Local: ");
        scanf("%d", &palp_local);

        // Validação simples (só para não quebrar o programa)
        if (palp_suspeito < 0 || palp_suspeito >= NUM_OPCOES ||
            palp_arma < 0 || palp_arma >= NUM_OPCOES ||
            palp_local < 0 || palp_local >= NUM_OPCOES) {
            printf("Palpite invalido! Tente numeros entre 0 e 3.\n");
            continue; // Pula para a próxima tentativa
        }

        // 4. Verifica se o jogador acertou
        if (palp_suspeito == solucao_suspeito &&
            palp_arma == solucao_arma &&
            palp_local == solucao_local)
        {
            // Acertou tudo!
            acertou_tudo = 1;
        } else {
            // Não acertou, vamos dar as dicas
            printf("\n--- DICAS DA SUA TENTATIVA ---\n");

            if (palp_suspeito == solucao_suspeito) {
                printf("[O] O SUSPEITO esta CORRETO!\n");
            } else {
                printf("[X] O suspeito esta errado.\n");
            }

            if (palp_arma == solucao_arma) {
                printf("[O] A ARMA esta CORRETA!\n");
            } else {
                printf("[X] A arma esta errada.\n");
            }

            if (palp_local == solucao_local) {
                printf("[O] O LOCAL esta CORRETO!\n");
            } else {
                printf("[X] O local esta errado.\n");
            }
            
            printf("-------------------------------\n");
            printf("Parece que nao foi isso... Tente novamente!\n");
        }
    }

    // 5. Mensagem de Vitória
    printf("\n\n****************************************\n");
    printf("PARABENS, DETETIVE!\n");
    printf("Voce resolveu o caso em %d tentativas!\n", tentativas);
    printf("O crime foi cometido por: %s\n", SUSPEITOS[solucao_suspeito]);
    printf("Com a arma: %s\n", ARMAS[solucao_arma]);
    printf("No local: %s\n", LOCAIS[solucao_local]);
    printf("****************************************\n");

    return 0;
}