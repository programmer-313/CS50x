#include <stdio.h>
#include "cs50.h"

int main(void) {
    int n;
    printf("%d \n", n);    // n is assigned random integer value every time if n isn't assigned any value

    // ____ while loop _________
    while (true) {
        n = get_int("What's n? ");
        if (!(n < 0)) {
            break;
        }
        // else {
        //     break;
        // }
    }
    for (int i = 0; i < n; i++) {
        printf("Meow. \n");
    }

    // ____ do while loop ______
    int m;
    do {
        m = get_int("What's m? ");
    } 
    while (m < 0);

    for (int j = 0; j < m; j++) {
        printf("BHAO BHAO :). \n");
    }
    return 0;
}