#include <stdio.h>
#include "cs50.h"


int main(void) {
    // would print 4 characters horizontally
    for (int i = 0; i < 4; i++) {
        printf("?");
    }
    printf("\n");

    // would print 3 characters vertically
    for (int j = 0; j < 3; j++) {
        printf("#\n");
    }

    // variables can be declared as constants by adding "const" before its type while declaring it, also called read 
    // only variable and its reassignment would give error, if we only declare const without assigning it a value the we 
    // can't assign it value afterwards and its random arbitrary value would be stored automatically by system while 
    // declaring it

    const int total_rows = 5;
    const int total_cols = 4;
    
    // printf("%d", total_cols);
    // total_cols = 44;
    // it would 5*4 block
    for (int row = 0; row < total_rows; row++) {
        for (int col = 0; col < total_cols; col++) {
            printf("$");
        }
        printf("\n");
        // if (!(row == 4)) {
        //     printf("\n");
        // }
    }
    // printf("\n");
}
