#include "cs50.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void _reinvent_upper_case(char in_string[]);
void _functional_upper_case(char in_string[]);

int main(void)
{
    char *in_string = get_string("Before: ");

    _reinvent_upper_case(in_string);

    _functional_upper_case(in_string);
    return 0;
}

void _reinvent_upper_case(char in_string[])
{
    printf("reinvented After: ");
    for (int i = 0, n = strlen(in_string); i < n; i++)
    {
        if (in_string[i] >= 'a' && in_string[i] <= 'z')
        {
            printf("%c", in_string[i] - 32);
        }
        else
        {
            printf("%c", in_string[i]);
        }
    }
    printf("\n");
}

void _functional_upper_case(char in_string[])
{
    printf("Functional After: ");
    for (int i = 0, n = strlen(in_string); i < n; i++)
    {
        printf("%c", toupper(in_string[i]));
    }
    printf("\n");
}
