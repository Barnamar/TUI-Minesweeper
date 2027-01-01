#ifndef MINESWEEPER_BACKEND
#define MINESWEEPER_BACKEND
typedef struct {
    char* plansza;
    char* tabela_odkryc;
} pole;

pole generuj_plansze(int r, int c, int bombnumb, int first_r, int first_c);
void swap(char*, char*); // funkcja swab
int isb(char* plansza, int i, int j, int c, int r);
int ruch_gracza(int player_row, int player_col, int tab_rows, int tab_cols, pole field);
void zwolnij_plansze(pole field);
#endif
