#include <stdio.h>
#include <stdlib.h>
#include <time.h>
char* generuj_plansze(int r, int c, int bombprc, int first_r, int first_c);
void swap(char*, char*);
int isb(char* plansza, int i, int j, int c, int r);
int main(void)
{
    srand(time(NULL));
    char* planszeta = generuj_plansze(10, 10, 30, 0, 0);
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf(" %c ", (planszeta[i * 10 + j]));
        }
        printf("\n");
    }
}

char* generuj_plansze(int r, int c, int bombnumb, int first_r, int first_c)
{
    srand(time(NULL));
    char* plansza = calloc(r * c, sizeof(char));
    for (int i = 0; i < r * c; i++) {
        if (i < bombnumb) {
            plansza[i] = '*';
        } else {
            plansza[i] = '_';
        }
    }

    for (int i = r * c - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        swap(&plansza[i], &plansza[j]);
    }
    int first = first_r * c + first_c;
    if (plansza[first] == '*') {
        for (int k = 0; k < r * c; k++) {
            if (plansza[k] != '*') {
                swap(&plansza[first], &plansza[k]);
                break;
            }
        }
    }
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++) {
            if (plansza[i * c + j] == '*')
                continue;
            int suma_bomb = 0;
            suma_bomb = isb(plansza, i - 1, j - 1, c, r) + isb(plansza, i, j - 1, c, r) + isb(plansza, i + 1, j - 1, c, r) + isb(plansza, i - 1, j, c, r) + isb(plansza, i + 1, j, c, r) + isb(plansza, i - 1, j + 1, c, r) + isb(plansza, i, j + 1, c, r) + isb(plansza, i + 1, j + 1, c, r);
            plansza[i * c + j] = (char)(suma_bomb + 48);
        }
    return plansza;
}
void swap(char* a, char* b)
{
    char temp = *a;
    *a = *b;
    *b = temp;
}
int isb(char* plansza, int i, int j, int c, int r)
{
    if (i < 0 || i >= r || j < 0 || j >= c)
        return 0;
    return plansza[i * c + j] == '*';
}
