#include <stdio.h>
#include "cs50.h"


int get_number(void);
void meow(int times);


int main(void) {
    int times = get_number();
    meow(times=times);
}


int get_number(void) {
    int n;
    do {
        n = get_int("How many times u wanna see meow? ");
    }
    while (n < 0);

    return n;
}


void meow(int times) {
    for (int i = 0; i < times; i++) {
        printf("MEOWWWWW :)\n");
    }
}
