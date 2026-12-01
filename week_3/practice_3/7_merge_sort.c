#include <stdio.h>

int merge_sort(int arr[], size_t arr_len, int sorted_arr[]);
int merge_sorted_arrays(int left_sorted_arr[], int right_sorted_arr[], size_t left_arr_len, size_t right_arr_len, int sorted_arr[]);
void print_arr(int arr[], size_t arr_len);

int main(void)
{
    int arr[] = {7, 2, 5, 4, 1, 6, 0, 3};
    size_t arr_len = sizeof(arr) / sizeof(arr[0]);

    // sort array using merge sort
    int sorted_arr[arr_len];
    merge_sort(arr, arr_len, sorted_arr);

    // now print the original and sorted array
    printf("Initial Array: ");
    print_arr(arr, arr_len);

    printf("Sorted Array: ");
    print_arr(sorted_arr, arr_len);
}

int merge_sort(int arr[], size_t arr_len, int sorted_arr[])
{
    // returned with only element filled up if array is having length of 1
    if (arr_len == 1)
    {
        sorted_arr[0] = arr[0];
        return 0;
    }

    // finding the midpoint index of array
    size_t mid_ind = arr_len / 2;
    if (arr_len % 2 == 0)    // subtracting 1 from mid index if array length is even 
    {
        mid_ind -= 1;
    }

    // making the left and right half arrays with mid_ind as mid point 
    size_t left_arr_len = mid_ind + 1;
    size_t right_arr_len = arr_len - (mid_ind + 1);
    
    int left_half_arr[left_arr_len];
    int right_half_arr[right_arr_len];

    for (size_t i = 0; i < left_arr_len; i++)
    {
        left_half_arr[i] = arr[i];
    }

    int right_half_arr_st_ind = mid_ind + 1; 
    for (size_t j = 0; j < right_arr_len; j++)
    {
        right_half_arr[j] = arr[j+right_half_arr_st_ind];
    }

    // declaring its sorted arrays for passing their pointers for recursion for sorting both halves
    int left_sorted_arr[left_arr_len];
    int right_sorted_arr[right_arr_len];

    // making recursive calls for sorting both halves
    merge_sort(left_half_arr, left_arr_len, left_sorted_arr);
    merge_sort(right_half_arr, right_arr_len, right_sorted_arr);

    // merge both sorted halves
    merge_sorted_arrays(left_sorted_arr, right_sorted_arr, left_arr_len, right_arr_len, sorted_arr);

    return 0;
}

int merge_sorted_arrays(int left_sorted_arr[], int right_sorted_arr[], size_t left_arr_len, size_t right_arr_len, int sorted_arr[])
{
    size_t left_ind = 0;
    size_t right_ind = 0;
    size_t sorted_ind = 0;
    
    // comparing both sorted arrays and merging them together, in loop until atleast 1 of array's elems are merged 
    while (left_ind < left_arr_len && right_ind < right_arr_len)
    {
        if (left_sorted_arr[left_ind] <= right_sorted_arr[right_ind])
        {
            sorted_arr[sorted_ind] = left_sorted_arr[left_ind];
            left_ind++;
        }
        else    // right array's next value < left array's next value 
        {
            sorted_arr[sorted_ind] = right_sorted_arr[right_ind];
            right_ind++;
        }

        // incremented the sorted index
        sorted_ind++;
    }

    // now merging the rest of either of 2 remaining array
    if (left_ind < left_arr_len)
    {
        for (size_t i = left_ind; i < left_arr_len; i++)
        {
            sorted_arr[sorted_ind] = left_sorted_arr[i];
            sorted_ind++;
        }
    }
    else    // right index < right array length
    {
        for (size_t j = right_ind; j < right_arr_len; j++)
        {
            sorted_arr[sorted_ind] = right_sorted_arr[j];
            sorted_ind++;
        }
    }

    return 0;
}

void print_arr(int arr[], size_t arr_len)
{
    for (int i = 0; i < arr_len; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");
}
