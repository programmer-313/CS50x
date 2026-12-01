#include "cs50.h"
#include <stdio.h>

float average(int arr_len, int scores_arr[]);

int main(void) 
{
    const int N = 3;
    int scores[N];
    for (int i = 0; i < N; i++)
    {
        scores[i] = get_int("Score %i: ", i + 1);
    }

    printf("Average: %f", average(N, scores));
    return 0;
}

float average(int arr_len, int scores_arr[])
{
    long double sum = 0;
    for (int i = 0; i < arr_len; i++)
    {
        sum += scores_arr[i];
    }

    return sum / arr_len;
}