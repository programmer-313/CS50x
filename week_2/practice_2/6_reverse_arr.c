#include "cs50.h"
#include <stdio.h>
#include <string.h>

int main(void)
{
    // reversing the array of char of undefined length
    char *input_str = get_string("Input: ");

    int n = strlen(input_str);
    char rev_str[n + 1];

    for (int i = 0; i < n; i++)
    {
        rev_str[i] = input_str[n - i - 1];
    }

    rev_str[n] = '\0';  // if we dont terminate this reverse array with '\0' 
    // then chars would be printed from memory until the very next '\0' is obtained from mem address

    printf("Output: %s", rev_str);

    // reversing the array of undefied length of any data type except char
    // lets say we dont know the length of input array 
    int in_arr[5] = {3, 23, 65, 123, 122};
    
    // now determining size of in_arr
    size_t in_arr_size = sizeof(in_arr);
    size_t elem_size = sizeof(in_arr[0]);
    size_t arr_len = in_arr_size / elem_size;

    int out_arr[arr_len];

    for (size_t i = 0; i < arr_len; i++)
    {
        out_arr[i] = in_arr[arr_len - i - 1];
    }

    printf("Input array: ");
    for (size_t j = 0; j < arr_len; j++)
    {
        printf("%d ", in_arr[j]);
    }
    printf("\n");

    printf("Output array: ");
    for (size_t k = 0; k < arr_len; k++)
    {
        printf("%d ", out_arr[k]);
    }
    printf("\n");

    // array cant be copied from one variable to another using assignment 
    int ar_1[] = {1, 2, 3};
    int ar_2[3];
    // ar_2 = ar_1;    // would gave error assignment to expression with array type.
}
