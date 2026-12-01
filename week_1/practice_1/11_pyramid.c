#include <stdio.h>


int main(void) 
{
    int total_rows = 6;
    int total_cols = 6;

    // left aligned pyramid
    for (int row = 0; row < total_rows; row++) {
        for (int col = 0; col <= row; col++) {
            printf("#");
        }
        printf("\n");
    }

    // right aligned pyramid
    for (int row = 0; row < total_rows; row++) {
        int no_of_white_spaces = total_rows - row - 1;
        for (int col = 0; col < total_cols; col++) {
            if (col < no_of_white_spaces) {
                printf(" ");
            } 
            else {
                printf("#");
            }
        }
        printf("\n");
    }

    return 0;
}
