#include "cs50.h"
#include <stdio.h>

int main(void)
{
    int numbers[] = {10, 20, 30, 35, 50, 60};
    int number = get_int("Guess Number: ");

    for (int i = 0; i < 6; i++)
    {
        if (numbers[i] == number)
        {
            printf("You guessed it right.\n");
            return 0;
        }
    }

    printf("You guessed wrong.\n");
    return 1;
}
