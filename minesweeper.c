#include <stdio.h>
#include <stdlib.h>

void print_at_pos(int x, int y, int size, char character)
{
    int lines_up = (size + 1) - y;
    int cols_right = 3 * x + 2;

    // Move up to row y, move right to col x, print char, then return to bottom
    printf("\033[%dA\033[%dC%c\033[%dB\r", lines_up, cols_right, character, lines_up);
}

int main(int argc, int argv[])
{
    int size = 15;

    for(int i = 0; i <= size; i++)
    {
        for(int j = 0; j <= size; j++)
        {
            if(i != 0 && j != 0)
                printf("%3c", '*');
            else if (i == 0 && j == 0)
                printf("%3c", 'X');
            else if (i == 0 && j != 0)
                printf("%3d", j);
            else if (i != 0 && j == 0)
                printf("%3d", i);
        }
        printf("\n");
    }

    int pos_x;
    int pos_y; 
    int last_pos_x;
    int last_pos_y;
    while(pos_x != -1 && pos_y != -1)
    {
        // print_at_pos(last_pos_x, last_pos_y, size, '*');
        scanf(" %d %d", &pos_x, &pos_y);
        print_at_pos(pos_x, pos_y, size, 'H');
        last_pos_x = pos_x;
        last_pos_y = pos_y;
    }
    return 0;
}