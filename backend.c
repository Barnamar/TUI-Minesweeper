#include "backend.h"
#include <stdio.h>
#include <stdlib.h>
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
