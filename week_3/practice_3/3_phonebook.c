#include "cs50.h"
#include <stdio.h>
#include <string.h>

int main(void)
{
    char *names[] = {"Ahmed", "Ali", "John", "Akbar"};
    char *numbers[] = {"+1234567890", "+1234567890", "+1234567890", "+1234567890"};

    char *name = get_string("name: ");
    
    for (int i = 0; i < 4; i++)
    {
        if (strcmp(name, names[i]) == 0)
        {
            printf("Found: %s", numbers[i]);
            return 0;
        }
    }

    printf("Not Found\n");
}
