#include <stdio.h>
#include "cs50.h"


int main(void) {
    long dollars = 1;
    // char answer;
    while (true) {
        char answer = get_char("Here are $%i, Do u wanna double it? :) ", dollars);
        if (answer == 'y') {
            dollars *= 2;
        }
        else {
            break;
        }
    }
}