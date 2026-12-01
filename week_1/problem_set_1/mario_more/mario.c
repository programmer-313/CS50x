#include "cs50.h"
#include <stdio.h>

// major functions
int get_height(void);
void create_pyramid(int height);

// helper functions
void create_leftside_row(int height, int row_ind);
void create_rightside_row(int row_ind);

int main(void)
{
    int height = get_height();

    create_pyramid(height);

    return 0;
}

int get_height(void)
{
    int height;
    do
    {
        height = get_int("Height: ");
    }
    while (height <= 0 || height > 8);

    return height;
}

void create_pyramid(int height)
{
    for (int row_ind = 0; row_ind < height; row_ind++)
    {
        // left side of each row
        create_leftside_row(height, row_ind);

        // spacing of 2 #s between bricks
        printf("  ");

        // right side of each row
        create_rightside_row(row_ind);

        // newline at end of each row
        printf("\n");
    }
}

void create_leftside_row(int height, int row_ind)
{
    for (int col_ind = 0; col_ind < height; col_ind++)
    {
        if ((height - col_ind - 1) <= row_ind)
        {
            printf("#");
        }
        else
        {
            printf(" ");
        }
    }
}

void create_rightside_row(int row_ind)
{
    for (int col_ind = 0; col_ind <= row_ind; col_ind++)
    {
        printf("#");
    }
}