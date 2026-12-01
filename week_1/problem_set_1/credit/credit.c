#include "cs50.h"
#include <stdio.h>
#include <stdbool.h>

bool validate_card(char card_str[], int card_len);
bool validate_luhn_checksum(char card_str[], int card_len);

int main(void)
{
    long card_no = get_long("Number: ");

    char card_str[17];
    int card_len = sprintf(
        card_str, "%ld", card_no
    );

    if (
        !validate_card(card_str, card_len)
    )
    {
        printf("INVALID\n");
        return 0;
    }

    if (
        !validate_luhn_checksum(card_str, card_len)
    )
    {
        printf("INVALID\n");
        return 0;
    }

    if (card_str[0] == '4') {
        printf("VISA\n");
        return 0;
    }
    else if (
        card_str[0] == '3'
        && (
            card_str[1] == '4'
            || card_str[1] == '7'
        )
    ) {
        printf("AMEX\n");
        return 0;
    } else
    {
        printf("MASTERCARD\n");
        return 0;
    }
}

bool validate_card(char card_str[], int card_len)
{
    return (
        (
            card_len == 15
            && card_str[0] == '3'
            && (
                card_str[1] == '4'
                || card_str[1] == '7'
            )
        )
        || (
            (
                card_len == 13
                || card_len == 16
            )
            && card_str[0] == '4'
        )
        || (
            card_len == 16
            && card_str[0] == '5'
            && (
                card_str[1] == '1'
                || card_str[1] == '2'
                || card_str[1] == '3'
                || card_str[1] == '4'
                || card_str[1] == '5'
            )
        )
    );
}

bool validate_luhn_checksum(char card_str[], int card_len)
{
    int product_sum = 0;
    int other_sum = 0;

    bool len_is_even = card_len % 2 == 0;

    for (int i = 0; i <= card_len - 1; i++)
    {
        int digit = card_str[i] - '0';

        if (
            (len_is_even && ((i + 1) % 2 == 1))
            || (!len_is_even && ((i + 1) % 2 == 0))
        )
        {
            int product = digit * 2;
            if (product >= 10) {
                product_sum += (
                    (product / 10) + (product % 10)
                );
            } else {
                product_sum += product;
            }
        } else {
            other_sum += digit;
        }
    }

    return (product_sum + other_sum) % 10 == 0;
}