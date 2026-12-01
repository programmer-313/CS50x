#include <stdio.h>

void print_arr(int arr[], size_t arr_len);
void bubble_sort(int arr[], int arr_len);

int main(void)
{
    int arr[] = {7, 2, 5, 4, 1, 6, 0, 3};
    int arr_len = 8;

    //initial unsorted array
    print_arr(arr, arr_len);

    // sort array using bubble sort
    bubble_sort(arr, arr_len);

    // print sorted array
    print_arr(arr, arr_len);
    return 0;
}

void bubble_sort(int arr[], int arr_len)
{
    for (int i = 0; arr_len > 1 && i < arr_len - 1; i++)
    {
        int swapped = 0;
        for (int j = 0; j < arr_len - i - 1; j++)
        {
            if (arr[j] > arr[j+1])
            {
                int sm_val = arr[j+1];
                arr[j+1] = arr[j];
                arr[j] = sm_val;

                swapped = 1;
            }
        }

        if (!swapped)
        {
            break;
        }
    }
}

void print_arr(int arr[], size_t arr_len)
{
    for (int i = 0; i < arr_len; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");
}
