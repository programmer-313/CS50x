#include "cs50.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

int compute_L_and_S(char text[], double *L, double *S);
int calculate_index(double L, double S);
int present_readability_level(int index);

int main(void)
{
    char *text = get_string("Text: ");

    double L, S;
    compute_L_and_S(text, &L, &S);

    int index = calculate_index(L, S);

    present_readability_level(index);

    return 0;
}

int compute_L_and_S(char text[], double *L, double *S)
{
    int no_of_letters = 0;
    int no_of_sentences = 0;
    int no_of_words = 0;

    for (int i = 0, n = strlen(text); i < n; i++)
    {
        if (i != 0 && text[i] == ' ' && text[i - 1] != ' ')
        {
            no_of_words += 1;
        }
        else if (i != 0 && (text[i] == '.' || text[i] == '?' || text[i] == '!') &&
                 (text[i - 1] != '.' && text[i - 1] != '?' && text[i - 1] != '!'))
        {
            no_of_sentences += 1;
            if (n > 0 && i == n - 1)
            {
                no_of_words += 1;
            }
        }
        if ((text[i] >= 'A' && text[i] <= 'Z') || (text[i] >= 'a' && text[i] <= 'z'))
        {
            no_of_letters += 1;
        }
    }

    if (no_of_words > 0)
    {
        *L = (no_of_letters / (double) no_of_words) * 100.0;
        *S = (no_of_sentences / (double) no_of_words) * 100.0;
    }
    else
    {
        *L = 0.0;
        *S = 0.0;
    }

    return 0;
}

int calculate_index(double L, double S)
{
    double precise_index = 0.0588 * L - 0.296 * S - 15.8;
    return round(precise_index);
}

int present_readability_level(int index)
{
    if (index < 0)
    {
        printf("Before Grade 1\n");
        return 0;
    }
    if (index >= 16)
    {
        printf("Grade 16+\n");
        return 0;
    }
    printf("Grade %i\n", index);
    return 0;
}
