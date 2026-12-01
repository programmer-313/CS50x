#include "cs50.h"
#include <stdio.h>
#include <string.h>

int _naive_string_length_calculation(char name[]);

int main(void)
{
    char *name = get_string("Input: ");
    
    int naive_len = _naive_string_length_calculation(name);

    printf("Naive length of string is: %i\n", naive_len);
    printf("Functional length of string is: %i\n", strlen(name));

    printf("Output: ");
    for (int i = 0, n = strlen(name); i < n; i++)
    {
        printf("%c", name[i]);
    }
    printf("\n");
}

int _naive_string_length_calculation(char name[])
{
    int n = 0;
    while (name[n] != '\0')
    {
        n++;
    }

    return n;
}
