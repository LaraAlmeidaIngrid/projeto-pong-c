#include "bibtela.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define LINHAS 24
#define COLUNAS 80
#define TAM_RAQUETE 4
#define PONTOS_VITORIA 5

int main(void) {
    srand((unsigned int) time(NULL));

    init_screen(LINHAS, COLUNAS);
    init_cores(); // para colorir o jogo

    char jogar_novamente;

    do {

    // 0. TELA INICIAL DE BOAS-VINDAS

    clear_screen();

    ativar_cor(COR_BORDA);
    xywindow(0, 0, LINHAS - 1, COLUNAS - 1, 2); // Desenha a borda externa
    desativar_cor(COR_BORDA);
    
    ativar_cor(COR_TITULO);
    xyprint(3, 27, "      BEM-VINDO AO      ");
    xyprint(4, 27, " ____   ___  _   _  ____ ");
    xyprint(5, 27, "|  _ \\ / _ \\| \\ | |/ ___|");
    xyprint(6, 27, "| |_) | | | |  \\| | |  _ ");
    xyprint(7, 27, "|  __/| |_| | |\\  | |_| |");
    xyprint(8, 27, "|_|    \\___/|_| \\_|\\____|");
    desativar_cor(COR_TITULO);


    xyprint(10, 22, "CONTROLES:");
    xyprint(11, 22, "Jogador 1 (Esquerda): W / S");
    xyprint(12, 22, "Jogador 2 (Direita) : Setas");

    xyprint(15, 22, "OBJETIVO:");
    xyprintint(16, 22, "Vence quem fizer %d pontos primeiro!", PONTOS_VITORIA);

    xyprint(17, 22, "ESCOLHA O MODO DE JOGO:");
    xyprint(18, 22, "[1] 1 JOGADOR (Contra o PC)");
    xyprint(19, 22, "[2] 2 JOGADORES (Contra um colega)");
    xyprint(21, 22, "Digite 1 ou 2 e aperte Enter: ");
    
    esperar_teclado(1); // Coloca o teclado em modo bloqueante (espera digitar)
    char modo_jogo = xygetch(21, 52);   // faz a leitura do "1" e "2" que o jogador digitar 

    // ==========================================

    clear_screen();
    ativar_cor(COR_BORDA);
    xywindow(0, 0, LINHAS - 1, COLUNAS - 1, 2);
    desativar_cor(COR_BORDA);

    ativar_cor(COR_TITULO);
    xyprint(5, 22, "+-----------------------------------+");
    xyprint(6, 22, "|   ESCOLHA A VELOCIDADE DA BOLA    |");
    xyprint(7, 22, "+-----------------------------------+");
    xyprint(8,  22, "|                                   |");
    xyprint(9,  22, "|   [1] FACIL   (lenta)     [>  ]   |");
    xyprint(10, 22, "|   [2] MEDIO   (normal)    [>> ]   |");
    xyprint(11, 22, "|   [3] DIFICIL (rapida)    [>>>]   |");
    xyprint(12, 22, "|                                   |");
    xyprint(13, 22, "+-----------------------------------+");
    desativar_cor(COR_TITULO);
    xyprint(15, 22, "Digite 1, 2 ou 3 e aperte Enter: ");

   
    esperar_teclado(1);
    char nivel = xygetch(14, 58);

    int tempo_frame = 55000; // padrão
    if (nivel == '1'){
        tempo_frame = 75000; // lento
    } else if (nivel == '3'){
        tempo_frame == 35000; // rápido
    }

    // ==========================================

        // Posições iniciais das raquetes na matriz
        int r1_x = 10;
        int r2_x = 10;

        // Coordenadas da bola (centro da matriz)
        int bola_x = LINHAS / 2;
        int bola_y = COLUNAS / 2;

        // Vetores de velocidade da bola
        int vx = (rand() % 2 == 0) ? 1 : -1;
        int vy = (rand() % 2 == 0) ? 1 : -1;

        // Placar
        int pontos_p1 = 0;
        int pontos_p2 = 0;

        // 1. Limpa a tela e desenha o cenário fixo UMA ÚNICA VEZ antes do loop
        clear_screen();
        ativar_cor(COR_BORDA);
        xywindow(0, 0, LINHAS - 1, COLUNAS - 1, 2);
        xyhline(2, 1, COLUNAS - 2, "-"); // barra divisória do placar
        for (int i = 3; i < LINHAS - 1; i += 2) { // começa a rede na linha 3
            xyprint(i, COLUNAS / 2, "|");
        }
        desativar_cor(COR_BORDA);
        
        esperar_teclado(0); // Volta para modo não-bloqueante para o jogo rodar fluido

        // 2. Loop principal do jogo (encerra ao atingir 5 pontos)
        while (pontos_p1 < PONTOS_VITORIA && pontos_p2 < PONTOS_VITORIA) {
            // Guarda as posições atuais antes de atualizar
            int ant_r1_x = r1_x;
            int ant_r2_x = r2_x;
            int ant_bola_x = bola_x;
            int ant_bola_y = bola_y;

            // Renderiza Placar
            // Placar Jogador 1 (ciano, combinando com a raquete 1)
            ativar_cor(COR_P1);
            xyprintint(1, 18, "[ P1: %d ]", pontos_p1);
            desativar_cor(COR_P1);

            // Separador central estilizado
            ativar_cor(COR_TITULO);
            xyprint(1, 37, "~ VS ~");
            desativar_cor(COR_TITULO);

            // Placar Jogador 2 (rosa, combinando com a raquete 2)
            ativar_cor(COR_P2);
            xyprintint(1, 48, "[ P2: %d ]", pontos_p2);
            desativar_cor(COR_P2);

            // Renderiza as Raquetes com bloco sólido nativo do curses (border = 3)
            ativar_cor(COR_P1);
            xywindow(r1_x, 3, r1_x + TAM_RAQUETE - 1, 3, 3);
            desativar_cor(COR_P1);

            ativar_cor(COR_P2);
            xywindow(r2_x, COLUNAS - 4, r2_x + TAM_RAQUETE - 1, COLUNAS - 4, 3);
            desativar_cor(COR_P2);

            // Renderiza a Bola na matriz
            ativar_cor(COR_BOLA);
            xyprintch(bola_x, bola_y, 'O');
            desativar_cor(COR_BOLA);

            // Lê as teclas para mover as raquetes
            ler_teclado(&r1_x, &r2_x, TAM_RAQUETE, LINHAS);

            if (modo_jogo == '1') {
                if (rand() % 10 < 7) {   // 70% de chance do pc vencer caso o jogador queira jogar contra o pc
                    if (bola_x > r2_x + 1 && r2_x + TAM_RAQUETE - 1 < LINHAS - 2) {
                        r2_x++;
                    } else if (bola_x < r2_x + 1 && r2_x > 3){
                        r2_x--;
                    }
                }
            }

            // Atualização da posição da bola
            bola_x += vx;
            bola_y += vy;

            // Colisão com as bordas superior e inferior da matriz
            if (bola_x <= 3 || bola_x >= LINHAS - 2) {
                vx = -vx;
            }

            // Colisão com a Raquete 1 (Esquerda)
            if (bola_y == 4 && bola_x >= r1_x && bola_x <= r1_x + TAM_RAQUETE - 1) {
                vy = -vy;
            }

            // Colisão com a Raquete 2 (Direita)
            if (bola_y == COLUNAS - 5 && bola_x >= r2_x && bola_x <= r2_x + TAM_RAQUETE - 1) {
                vy = -vy;
            }

            // Ponto do Jogador 2 (Bola passou da esquerda)
            if (bola_y <= 1) {
                pontos_p2++;
                bola_x = LINHAS / 2;
                bola_y = COLUNAS / 2;
                vy = 1;
                vx = (rand() % 2 == 0) ? 1 : -1;
            }

            // Ponto do Jogador 1 (Bola passou da direita)
            if (bola_y >= COLUNAS - 2) {
                pontos_p1++;
                bola_x = LINHAS / 2;
                bola_y = COLUNAS / 2;
                vy = -1;
                vx = (rand() % 2 == 0) ? 1 : -1;
            }

            // Pausa de 55ms para deixar o jogo mais lento e fácil de controlar 
            usleep(tempo_frame);

            // Apaga apenas a posição anterior da bola
            xyprintch(ant_bola_x, ant_bola_y, ' ');

            // Restaura o traço da rede central se a bola acabou de passar por cima dele
            if (ant_bola_y == COLUNAS / 2 && ant_bola_x >= 3 && ant_bola_x < LINHAS - 1 && ant_bola_x % 2 == 1) {
                ativar_cor(COR_BORDA);
                xyprint(ant_bola_x, COLUNAS / 2, "|");
                desativar_cor(COR_BORDA);
            }

            // Apaga as posições antigas das raquetes somente se elas mudaram de lugar
            if (ant_r1_x != r1_x) {
                for (int k = 0; k < TAM_RAQUETE; k++) {
                    xyprintch(ant_r1_x + k, 3, ' ');
                }
            }
            if (ant_r2_x != r2_x) {
                for (int k = 0; k < TAM_RAQUETE; k++) {
                    xyprintch(ant_r2_x + k, COLUNAS - 4, ' ');
                }
            }
        }

        // 3. Tela de encerramento
        clear_screen();

        ativar_cor(COR_BORDA);
        xywindow(0, 0, LINHAS - 1, COLUNAS - 1, 2);
        desativar_cor(COR_BORDA);

        ativar_cor(COR_TITULO);
        xyprint(4, 18, " ___ ___ __  __   ___  ___     _  ___   ___  ___  ");
        xyprint(5, 18, "| __|_ _|  \\/  | |   \\| __|   | |/ _ \\ / __|/ _ \\ ");
        xyprint(6, 18, "| _| | || |\\/| | | |) | _|  _ | | (_) | (_ | (_) |");
        xyprint(7, 18, "|_| |___|_|  |_| |___/|___| \\__/ \\___/ \\___|\\___/ ");
        desativar_cor(COR_TITULO);

        ativar_cor(COR_PLACAR);
        if (pontos_p1 >= PONTOS_VITORIA) {
            xyprint(10, 27, "*** VENCEDOR: JOGADOR 1! ***");
        } else {
            xyprint(10, 27, "*** VENCEDOR: JOGADOR 2! ***");
        }
        desativar_cor(COR_PLACAR);

        xyprint(12, 26, "Placar Final: ");
        xyprintint(12, 40, "P1: %d", pontos_p1);
        xyprint(12, 46, "x");
        xyprintint(12, 49, "P2: %d", pontos_p2);

        xyprint(15, 20, "Deseja jogar novamente? (S/N): ");

        esperar_teclado(1);
        jogar_novamente = xygetch(15, 51);

    } while (jogar_novamente == 's' || jogar_novamente == 'S');

    end_screen();
    return 0;
}
