#include <stdio.h>

void print_arr(int arr[], size_t arr_len);
void selection_sort(int arr[], size_t arr_len);

int main(void)
{
    int arr[] = {7, 2, 5, 4, 1, 6, 0, 3};
    //determining the size of array
    size_t arr_len = sizeof(arr) / sizeof(arr[0]);

    // printing initial array
    print_arr(arr, arr_len);

    // sorting array using selection sort
    selection_sort(arr, arr_len);

    // printing sorted array
    print_arr(arr, arr_len);
}

void selection_sort(int arr[], size_t arr_len)
{
    for (int i = 0; i < arr_len; i++)
    {
        int sm_val_ind = i;

        for (int j = i + 1; j < arr_len; j++)
        {
            if (arr[j] < arr[sm_val_ind])
            {
                sm_val_ind = j;
            }
        }

        // swapping with smaller value for current index
        int sm_val = arr[sm_val_ind];
        arr[sm_val_ind] = arr[i];
        arr[i] = sm_val;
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
