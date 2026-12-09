/*
* Function implementations
*/
#include "bibtela.h"

/*
* Global variables
*/
WINDOW *my_screen;   // main global screen

/**
 * Create and define main screen dimensions
 * 
 * @param[in] x qty. of lines.
 * @param[in] y qty. of columns.
 * 
 */
void init_screen(int x, int y) {
    initscr();
    my_screen = newwin(x, y, 0, 0);
    cbreak();
    noecho();                 // para as letras não aparecerem nas bordas do programa
    curs_set(0);              // Esconde o cursor branco em cima da bola
    nodelay(my_screen, TRUE); // função para a bola não congelar enquanto aguarda a tecla ser apertada
    keypad(my_screen, TRUE);  // função para reconhecer as setas do teclado
    wrefresh(my_screen);
}


/**
 * End screen created by ini_screen function.
 * 
 */
void end_screen(void) {
    endwin();
}


/**
 * Clear all screen.
 * 
 */
void clear_screen(void) {
    wclear(my_screen);
}


/**
 * Move the cursor to coordinate defined by x line and y column.
 * 
 * @param[in] x coordinate line.
 * @param[in] y coordenate column.
 * 
 */
void xygoto(int x, int y) {
    wmove(my_screen, x, y);
    wrefresh(my_screen);
}


/**
 * Print a string from x line and y column.
 * 
 * @param[in] x line of init point to show the string.
 * @param[in] y column of init point to show the string.
 * @param[in] str string to print.
 * @return Returns lenght of string printed.
 * 
 */
int xyprint(int x, int y, const char* str) {
    mvwprintw(my_screen, x, y, "%s", str);
    wrefresh(my_screen);
    return strlen(str);
}

/**
 * Print a char from x line and y column.
 * 
 * @param[in] x line of init point to show the string.
 * @param[in] y column of init point to show the string.
 * @param[in] ch char to print.
 * 
 */
void xyprintch(int x, int y, const char ch) {
    mvwaddch(my_screen, x, y, ch);
    wrefresh(my_screen);
}


/**
 * Print a integer from x line and y column.
 * 
 * @param[in] x line of init point to show the string.
 * @param[in] y column of init point to show the string.
 * @param[in] mask string of mask to print.
 * @param[in] num integer number to print.
 * 
 */
void xyprintint(int x, int y, const char* mask, const int num) {
    mvwprintw(my_screen, x, y, mask, num);
    wrefresh(my_screen);
}


/**
 * Print a float from x line and y column.
 * 
 * @param[in] x line of init point to show the string.
 * @param[in] y column of init point to show the string.
 * @param[in] mask string of mask to print.
 * @param[in] num float number to print.
 * 
 */
void xyprintfloat(int x, int y, const char* mask, const float num) {
    mvwprintw(my_screen, x, y, mask, num);
    wrefresh(my_screen);
}

/**
 * Input a string like scanf() on a screen coordinate.
 * 
 * @param[in] x line of init point to show the string.
 * @param[in] y column of init point to show the string.
 * @param[in] mask string of mask to print.
 * @param[in] str input string.
 * 
 */
void xyscanfstr(int x, int y, const char* mask, char* str) {
    xygoto(x, y);
    wscanw(my_screen, mask, str);
}


/**
 * Input a integer number like scanf() on a screen coordinate.
 * 
 * @param[in] x line of init point to show the string.
 * @param[in] y column of init point to show the string.
 * @param[in] mask string of mask to print.
 * 
 */
void xyscanfint(int x, int y, const char* mask, int* number) {
    xygoto(x, y);
    wscanw(my_screen, mask, number);
}


/**
 * Input a integer number like scanf() on a screen coordinate.
 * 
 * @param[in] x line of init point to show the string.
 * @param[in] y column of init point to show the string.
 * @param[in] mask string of mask to print.
 * 
 */
void xyscanfloat(int x, int y, const char* mask, float* number) {
    xygoto(x, y);
    wscanw(my_screen, mask, number);
}

/**
 * Input a char like getch() on a screen coordinate.
 * 
 * @param[in] x line of init point to show the string.
 * @param[in] y column of init point to show the string.
 * @param[out] input char.
 * 
 */
char xygetch(int x, int y) {
    char ch[1];
    mvwscanw(my_screen, x, y, "%c", ch);
    return ch[0];
}


/**
 * Show a horizontal line.
 * 
 * @param[in] x line of line.
 * @param[in] y1 init column.
 * @param[in] y2 end column.
 * @param[in] ch character to draw the line (string type).
 * 
 */
void xyhline(int x, int y1, int y2, const char *ch) {
    for (int y=y1; y<=y2; y++) 
        xyprint(x, y, ch);
}

/**
 * Show a vertical line.
 * 
 * @param[in] y column of line.
 * @param[in] x1 init line.
 * @param[in] x2 end line.
 * @param[in] ch character to draw the line (string type).
 * 
 */
void xyvline(int y, int x1, int x2, const char *ch) {   
    for (int x=x1; x<=x2; x++) 
        xyprint(x, y, ch);
}

/**
 * Draw a window border using native curses ACS characters.
 * 
 * @param[in] x1 coordinate line of upper left coordinate.
 * @param[in] y1 coordinate column of upper left coordinate.
 * @param[in] x2 coordinate line of down right coordinate.
 * @param[in] y2 coordinate column of down right coordinate.
 * @param[in] border type of window. 1-Single, 2-Double (fallback to single), 3-Bold (block).
 * 
 */
void xywindow(int x1, int y1, int x2, int y2, int border) {
    chtype tl, tr, br, bl, h, v;

    if (border == 3) {
        tl = tr = br = bl = h = v = ' ' | A_REVERSE;
    } else {
        tl = ACS_ULCORNER;
        tr = ACS_URCORNER;
        br = ACS_LRCORNER;
        bl = ACS_LLCORNER;
        h  = ACS_HLINE;
        v  = ACS_VLINE;
    }

    // Upper left corner
    mvwaddch(my_screen, x1, y1, tl);

    // Upper right corner
    mvwaddch(my_screen, x1, y2, tr);

    // Down left corner
    mvwaddch(my_screen, x2, y1, bl);

    // Down right corner
    mvwaddch(my_screen, x2, y2, br);

    // Horizontal bars
    for (int y = y1 + 1; y <= y2 - 1; y++) {
        mvwaddch(my_screen, x1, y, h);
        mvwaddch(my_screen, x2, y, h);
    }

    // Vertical bars
    for (int x = x1 + 1; x <= x2 - 1; x++) {
        mvwaddch(my_screen, x, y1, v);
        mvwaddch(my_screen, x, y2, v);
    }

    wrefresh(my_screen);
}

void ler_teclado(int *r1_x, int *r2_x, int TAM_RAQUETE, int LINHAS ){ // função para movimentar as teclas

    int tecla;

    while((tecla = wgetch(my_screen)) != ERR){       // aqui o while deixa o funcionamento das teclas em loop
        
        if ((tecla == 'w' || tecla == 'W') && *r1_x > 1){  // a tecla w será usada pra subir
            (*r1_x)--;
        }
        if((tecla == 's' || tecla == 'S') && (*r1_x + TAM_RAQUETE - 1) < LINHAS - 2){ // a tecla s é usada para descer
            (*r1_x)++;
        }
        if((tecla == KEY_UP && *r2_x > 1)){ // já aqui é a seta para cima 
            (*r2_x)--;
        }
        if(tecla == KEY_DOWN && (*r2_x + TAM_RAQUETE - 1) < LINHAS - 2){ // seta para baixo
            (*r2_x)++;
        }
    }

}

void esperar_teclado(int ativar) { // controla se a leitura do teclado vai pausar o jogo ou não
    if (ativar == 1){ // espera o jogador digitar
        flushinp(); // limpar as teclas que ficaram apertadas durante o jogo
        nodelay(my_screen, FALSE);
    } else{
        nodelay(my_screen, TRUE); // aqui o getch vai ler o teclado sem travar o loop principal do jogo
    }
}

void init_cores(void) {
    if (has_colors()) {
        start_color();

#ifdef _WIN32
        // No Windows, usa COLOR_BLACK para as cores aparecerem normalmente
        int fundo = COLOR_BLACK;
#else
        // No Linux, usa o fundo padrão do terminal para evitar mancha cinza
        use_default_colors();
        int fundo = -1;
#endif

        init_pair(COR_BORDA,  COLOR_YELLOW,    fundo);
        init_pair(COR_P1,     COLOR_CYAN,    fundo);
        init_pair(COR_P2,     COLOR_RED,     fundo);
        init_pair(COR_BOLA,   COLOR_BLUE,  fundo);
        init_pair(COR_PLACAR, COLOR_MAGENTA,   fundo);
        init_pair(COR_TITULO, COLOR_MAGENTA, fundo);
    }
}

void ativar_cor(int cor) {
    wattron(my_screen, COLOR_PAIR(cor) | A_BOLD); // Liga a cor em negrito/brilhante
}

void desativar_cor(int cor) {
    wattroff(my_screen, COLOR_PAIR(cor) | A_BOLD); // Desliga a cor para não vazar no resto
}
