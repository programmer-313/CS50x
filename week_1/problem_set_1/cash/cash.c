#include "cs50.h"
#include <stdio.h>

int get_owed_change(void);
int min_change_coins(int change);

int main(void)
{
    int change = get_owed_change();
    printf("%d\n", min_change_coins(change));
}

int get_owed_change(void)
{
    int change;
    do
    {
        change = get_int("Change owed: ");
    }
    while (change <= 0);

    return change;
}

int min_change_coins(int change)
{
    int total_coins = 0;

    if (change >= 25)
    {
        int qr_dollar_coins = change / 25;
        change -= (qr_dollar_coins * 25);
        total_coins += qr_dollar_coins;
    }
    if (change >= 10)
    {
        int ten_cent_coins = change / 10;
        change -= (ten_cent_coins * 10);
        total_coins += ten_cent_coins;
    }
    if (change >= 5)
    {
        int five_cent_coins = change / 5;
        change -= (five_cent_coins * 5);
        total_coins += five_cent_coins;
    }

    if (change >= 1)
    {
        int one_cent_coins = change;
        change -= one_cent_coins;
        total_coins += one_cent_coins;
    }

    return total_coins;
}