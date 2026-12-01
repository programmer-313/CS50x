#include "cs50.h"
#include <stdio.h>
#include <string.h>

int main(void)
{
    char *cards[] = {"battleship", "boot", "cannon", "iron"};

    char *str = get_string("String: ");

    for (int i = 0; i < 4; i++)
    {
        if (strcmp(cards[i], str) == 0)
        {
            printf("Found\n");
            return 0;
        }
    }

    printf("Not Found\n");
    return 1;
}
