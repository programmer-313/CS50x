#include "cs50.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

int string_to_int(char key_str[], int *key);
void cipher_text(int input_len, char input_text[], int key, char ciphered_text[]);

// helper function
int raise_err(void);

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        return raise_err();
    }

    char *key_str = argv[1];

    int key = 0;

    if (string_to_int(key_str, &key) == 1)
    {
        return raise_err();
    }

    char *input_text = get_string("plaintext:  ");

    const int input_len = strlen(input_text);

    char ciphered_text[input_len + 1];

    cipher_text(input_len, input_text, key, ciphered_text);

    printf("ciphertext: %s\n", ciphered_text);
    return 0;
}

int string_to_int(char key_str[], int *key)
{
    for (int i = 0, n = strlen(key_str); i < n; i++)
    {
        if (!(key_str[i] >= '0' && key_str[i] <= '9'))
        {
            return 1;
        }

        *key += (key_str[i] - '0') * pow(10.0, n - i - 1);
    }
    return 0;
}

void cipher_text(int input_len, char input_text[], int key, char ciphered_text[])
{
    for (int i = 0; i < input_len; i++)
    {
        char in_char = input_text[i];
        if (in_char >= 'A' && in_char <= 'Z')
        {
            ciphered_text[i] = (((in_char - 'A') + key) % 26) + 'A';
        }
        else if (in_char >= 'a' && in_char <= 'z')
        {
            ciphered_text[i] = (((in_char - 'a') + key) % 26) + 'a';
        }
        else
        {
            ciphered_text[i] = in_char;
        }
    }
    ciphered_text[input_len] = '\0';
}

int raise_err(void)
{
    printf("Usage: ./caesar key\n");
    return 1;
}
