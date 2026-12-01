#include <stdio.h>
#include "cs50.h"


int main(void) {
    int x = get_int("WHATS X? ");
    int y = get_int("WHATS Y? ");

    printf("%f", x / y);
}