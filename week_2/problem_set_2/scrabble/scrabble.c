#include "cs50.h"
#include <stdio.h>
#include <string.h>

int compute_score(int ppc[], char words[]);
void declare_result(int p1_points, int p2_points);

int main(void)
{
    char *p1_words = get_string("Player 1: ");
    char *p2_words = get_string("Player 2: ");

    int ppc[] = {1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};

    int p1_points = compute_score(ppc, p1_words);
    int p2_points = compute_score(ppc, p2_words);

    declare_result(p1_points, p2_points);

    return 0;
}

int compute_score(int ppc[], char words[])
{
    int score = 0;
    for (int i = 0, n = strlen(words); i < n; i++)
    {
        if (words[i] >= 'A' && words[i] <= 'Z')
        {
            score += ppc[words[i] - 'A'];
        }
        else if (words[i] >= 'a' && words[i] <= 'z')
        {
            score += ppc[words[i] - 'a'];
        }
    }

    return score;
}

void declare_result(int p1_points, int p2_points)
{
    if (p1_points > p2_points)
    {
        printf("Player 1 wins!\n");
    }
    else if (p2_points > p1_points)
    {
        printf("Player 2 wins!\n");
    }
    else
    {
        printf("Tie!\n");
    }
}
