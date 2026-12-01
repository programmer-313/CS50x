# include <stdio.h>
# include "cs50.h"

int main(void) {
    int x = get_int("Whats x? ");
    int y = get_int("Whats y? ");
    if (x < y) {
        printf("X < Y \n");
    }
    else if (x > y) {
        printf("X > Y \n");
    }
    else {
        printf("X = Y");
    }
}