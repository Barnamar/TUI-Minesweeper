#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define BOMBNO 15
#define firow 4
#define ficol 5
typedef struct {
    char* plansza;
    char* tabela_odkryc; // stworzyłem aby się nie bawić z tablicami wskaźników.
} pole;

/* W JAKI SPOSÓB KODUJE TUTAJ PLANSZE
  - pole.plansza jest planszą rozgrywki. Jeśli dana jest na niej cyfra, oznacza ilość stykających się z nią bobm
  - pole.tabela_odkryc jest tablicą posiadającą informację o kafelkach które zostały odkryte. W taki sposób program działa na zasadzie maski.
  W JAKI SPOSÓB CHCIAŁBYM ABY TO WYGLĄDAŁO
  tabela_odkryc ma być pusta, ale jak chcesz to mozesz ją wypełnić jakimś placeholderem, żeby się łatwiej printowało bez ifa. Zakładam następujący słownik
  - null/coś innego - kafelek zakryty
  - 'O' - kafelek Odkryty
  - 'P' - flaga

  FUNKCJA RUCH GRACZA
  Ruch gracza przyjmuje zadane wartości. Jeśli ruch jest niepoprawny, zwraca 2. Jeśli ruch to bomba, zwraca '1'. Jeśli nie ma blędu, zwraca 0.

  Do twoich zadań należy:
  - stworzyć makefile i obsługę wejścia.
  - dostosować tamten frontend który zrobiłeś
  - pytać jak coś będzie niejasnego w kodzie

  Cały kommit będzie składał się z trzech plików. headera, funkcji i tego pliku testowego. Miłej zabawy!

  */
pole generuj_plansze(int r, int c, int bombnumb, int first_r, int first_c); // r,c rozmiar planszy, bombnumb - ilość bomb na planszy, first r/c - pierwsze ruchy
void swap(char*, char*); // funkcja swab
int isb(char* plansza, int i, int j, int c, int r); // czy komórka o i-tym wierszu i j-tej kolumnie na planszy rxc jest bombą
int ruch_gracza(int player_row, int player_col, int tab_rows, int tab_cols, pole field); // player_row/col to ruch gracza, tab_rows,cols potrzebne są do ograniczenia, field to plansze w/w
void zwolnij_plansze(pole field); // zwalnia pole
int main(void) // main został napisany w celu testów. pobaw się i napisz swój kod
{
    srand(time(NULL));
    pole field = generuj_plansze(ROWS, COLS, BOMBNO, firow, ficol);
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf(" %c ", (field.plansza[i * COLS + j]));
        }
        printf("\n");
    }
    printf("Proszę wprowadzić najpierw rząd, później kolumnę ruchu. Wykonam sprawdzenie czy jest to bomba.\n");
    ruch_gracza(firow, ficol, ROWS, COLS, field); // player_row/col to ruch gracza,

    int player_row;
    int player_col;
    scanf("%d", &player_row);
    scanf("%d", &player_col);

    ruch_gracza(player_row, player_col, ROWS, COLS, field); // player_row/col to ruch gracza,
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf(" %c ", (field.tabela_odkryc[i * COLS + j] == 'O' ? field.plansza[i * COLS + j] : '-'));
        }
        printf("\n");
    }
    zwolnij_plansze(field);
}

pole generuj_plansze(int r, int c, int bombnumb, int first_r, int first_c) // r,c są rozmiarami planszy bombnumb jest ilością bomb które chcemy zawrzeć w planszy. Ponadto podajemy pierwszy ruch uczestnika, tak aby można było na etapie generacji wykluczyć pojawienie się bomby w rzeczonym miejscu
{
    pole field;
    if ((field.plansza = calloc(r * c, sizeof(char))) == NULL || (field.tabela_odkryc = calloc(r * c, sizeof(char))) == NULL) {
        exit(-1);
    }

    for (int i = 0; i < r * c; i++) {
        if (i < bombnumb) {
            field.plansza[i] = '*';
        } else {
            field.plansza[i] = '_';
        }
    }

    for (int i = r * c - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        swap(&field.plansza[i], &field.plansza[j]);
    }
    int first = first_r * c + first_c;
    if (field.plansza[first] == '*') {
        for (int k = 0; k < r * c; k++) {
            if (field.plansza[k] != '*') {
                swap(&field.plansza[first], &field.plansza[k]);
                break;
            }
        }
    }
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++) {
            if (field.plansza[i * c + j] == '*')
                continue;
            int suma_bomb = 0;
            suma_bomb = isb(field.plansza, i - 1, j - 1, c, r) + isb(field.plansza, i, j - 1, c, r) + isb(field.plansza, i + 1, j - 1, c, r) + isb(field.plansza, i - 1, j, c, r) + isb(field.plansza, i + 1, j, c, r) + isb(field.plansza, i - 1, j + 1, c, r) + isb(field.plansza, i, j + 1, c, r) + isb(field.plansza, i + 1, j + 1, c, r);
            field.plansza[i * c + j] = (char)(suma_bomb + 48);
        }
    return field;
}
void swap(char* a, char* b)
{
    char temp = *a;
    *a = *b;
    *b = temp;
}
int isb(char* plansza, int i, int j, int c, int r) // isb sprawdza czy dany kafel jest bombą. i,j to odpowiednio rząd i kolumna komórki sprawdzanej, c,r, to wymiary tablicy.
{
    if (i < 0 || i >= r || j < 0 || j >= c)
        return 0;
    return plansza[i * c + j] == '*';
}
int ruch_gracza(int player_row, int player_col, int tab_rows, int tab_cols, pole field) // player_row/col to ruch gracza,
{
    if (player_row < 0 || player_row >= tab_rows || player_col < 0 || player_col >= tab_cols) {
        printf("ruch niepoprawny, kończę działanie programu.");
        return 2;
    }
    if (isb(field.plansza, player_row, player_col, tab_cols, tab_rows)) {
        printf("PUDŁO! BOMBA!");
        return 1;
    }

    if (field.tabela_odkryc[player_row * tab_cols + player_col] == 'O') {
        return 0;
    } else {
        field.tabela_odkryc[player_row * tab_cols + player_col] = 'O';
        if (field.plansza[player_row * tab_cols + player_col] == '0') {
            for (int a = player_row - 1; a <= player_row + 1; a++) {
                for (int b = player_col - 1; b <= player_col + 1; b++) {
                    if (player_col == b && player_row == a)
                        continue;
                    else if (a < 0 || a >= tab_rows || b < 0 || b >= tab_cols)
                        continue;
                    else
                        ruch_gracza(a, b, tab_rows, tab_cols, field);
                }
            }
        }
    }
    return 0;
}
void zwolnij_plansze(pole field)
{
    free(field.plansza);
    free(field.tabela_odkryc);
}
