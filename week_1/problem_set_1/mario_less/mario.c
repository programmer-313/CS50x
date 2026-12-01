#include "cs50.h"
#include <stdio.h>

int get_height(void);
void create_pyramid(int);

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
    while (height <= 0);

    return height;
}

void create_pyramid(int height)
{
    for (int row_ind = 0; row_ind < height; row_ind++)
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
        printf("\n");
    }
}