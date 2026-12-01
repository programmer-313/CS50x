#include "cs50.h"
#include <stdio.h>
#include <string.h>

int get_cipher_keys(char keys_str[], int cipher_keys[]);
int check_cipher_key_duplication(int current_index, int cipher_key, int cipher_keys[]);
void cipher_text(int input_len, char input_text[], int cipher_keys[], char ciphered_text[]);

// helper function
int raise_argv_err(void);
int raise_key_err(void);

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        return raise_argv_err();
    }

    char *keys_str = argv[1];

    int cipher_keys[26] = {0};

    if (get_cipher_keys(keys_str, cipher_keys) == 1)
    {
        return raise_key_err();
    }

    char *input_text = get_string("plaintext:  ");

    const int input_len = strlen(input_text);

    char ciphered_text[input_len + 1];

    cipher_text(input_len, input_text, cipher_keys, ciphered_text);

    printf("ciphertext: %s\n", ciphered_text);
    return 0;
}

int get_cipher_keys(char keys_str[], int cipher_keys[])
{
    if (strlen(keys_str) != 26)
    {
        return 1;
    }

    for (int i = 0; i < 26; i++)
    {
        char k_char = keys_str[i];

        if (k_char >= 'A' && k_char <= 'Z')
        {
            int cipher_key = k_char - 'A';

            if (check_cipher_key_duplication(i, cipher_key, cipher_keys) == 1)
            {
                return 1;
            }

            cipher_keys[i] = cipher_key;
        }
        else if (k_char >= 'a' && k_char <= 'z')
        {
            int cipher_key = k_char - 'a';

            if (check_cipher_key_duplication(i, cipher_key, cipher_keys) == 1)
            {
                return 1;
            }

            cipher_keys[i] = cipher_key;
        }
        else
        {
            return 1;
        }
    }
    return 0;
}

void cipher_text(int input_len, char input_text[], int cipher_keys[], char ciphered_text[])
{
    for (int i = 0; i < input_len; i++)
    {
        char in_char = input_text[i];
        if (in_char >= 'A' && in_char <= 'Z')
        {
            int in_ch_ind = in_char - 'A';
            ciphered_text[i] = cipher_keys[in_ch_ind] + 'A';
        }
        else if (in_char >= 'a' && in_char <= 'z')
        {
            int in_ch_ind = in_char - 'a';
            ciphered_text[i] = cipher_keys[in_ch_ind] + 'a';
        }
        else
        {
            ciphered_text[i] = in_char;
        }
    }
    ciphered_text[input_len] = '\0';
}

int check_cipher_key_duplication(int current_index, int cipher_key, int cipher_keys[])
{
    for (int j = 0; j < current_index; j++)
    {
        if (cipher_keys[j] == cipher_key)
        {
            return 1;
        }
    }
    return 0;
}

int raise_argv_err(void)
{
    printf("Usage: ./substitution key\n");
    return 1;
}

int raise_key_err(void)
{
    printf("Key must contain 26 alphabetical characters.\n");
    return 1;
}
