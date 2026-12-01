#include <stdio.h>

void _characters(void);
void _strings_with_indexes(void);
void _array_of_strings(void);

int main(void)
{
    _characters();
    _strings_with_indexes();
    _array_of_strings();
    return 0;
}

void _characters(void) 
{
    char c1 = 'H';
    char c2 = 'I';
    char c3 = '!';
    
    printf("%c%c%c\n", c1, c2, c3);
    printf("%i %i %i\n", c1, c2, c3);
}

void _strings_with_indexes(void)
{
    char greet[4] = "HI!";

    printf("whole strings: %s\n", greet);
    printf("string printed with index: %c%c%c%i\n", greet[0], greet[1], greet[2], greet[4]);    // the c would not stop and gave the index 
    // error and would return the actual value lying in the memory.
    printf("string ascii codes: %i %i %i %i\n", greet[0], greet[1], greet[2], greet[3], greet[4]);
}

void _array_of_strings(void)
{
    char *arr_of_chars[] = {
        "HI!", "BYE!"
    };

    printf("%s %s\n", arr_of_chars[0], arr_of_chars[1]);
    printf("__ Strings printed with their specific indexes ___\n");
    printf("%c%c%c %i\n", arr_of_chars[0][0], arr_of_chars[0][1], arr_of_chars[0][2], arr_of_chars[-1]);  // negative indexing would also 
    // produce the weird behaviour returning value of address present behind that variable's address
    printf("%c%c%c%c\n", arr_of_chars[1][0], arr_of_chars[1][1], arr_of_chars[1][2], arr_of_chars[1][3]);

    printf("%i %i %i %i\n", arr_of_chars[0][0], arr_of_chars[0][1], arr_of_chars[0][2], arr_of_chars[0][3]);  // 4th index value for string 
    // would be null terminator
}
