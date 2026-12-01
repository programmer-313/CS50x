#include <stdio.h>

int quick_sort(int arr[], int l, int r);
void print_arr(int arr[], size_t arr_len);
int partition(int arr[],  int l, int r, int *m);

int main(void)
{
    int arr[] = {6, 4, 8, 2, 9, 3, 9, 4, 7, 6, 1};
    size_t arr_len = sizeof(arr) / sizeof(arr[0]);

    // printing the initial array
    printf("Initial Array: ");
    print_arr(arr, arr_len);

    // sorting array using quick sort
    quick_sort(arr, 0, 10);

    // printing the sorted array
    printf("Sorted Array: ");
    print_arr(arr, arr_len);
}

int quick_sort(int arr[], int l, int r)
{
    // returning if only 1 element is left or obtained initially
    if (l >= r)
    {
        return 0;
    }

    /**
     * calling the partition function which would returning m, such that 
     * k is index iterating through l to r, A[k] <= A[m], when k < m
     * and A[k] > A[m], when k > m 
    */
    int m;
    partition(arr, l, r, &m);           
    
    int first_rec_r = m;

    if (first_rec_r > 0)
    {
        first_rec_r--;
    }

    // calling the quick sort recursively for left and right half
    quick_sort(arr, l, first_rec_r);
    quick_sort(arr, m + 1, r);

    return 0;
}

int partition(int arr[],  int l, int r, int *m)
{
    /** 
     * now the "j" would represent last index of all elements whose value would be lesser than or equal to 
     * pivot while "i" would be last index of all elements whose value would be greater than pivot
     * while iterating through array from indexes "l + 1" to "r". we are arr[l] as pivot. 
     * initial values of i and j would also be equal to l and would be incremented alongside iteration.
    */
    int pivot = arr[l];
    int i = l, j = l;

    for (int k = l + 1; k <= r; k++)
    {
        if (arr[k] <= pivot)
        {
            if (i == l)
            {
                // as "i" is still == l, thats why all iteration were <= arr[k], so modify j value simply 
                j = k;
                continue;
            }
            /**
             * as above cond is not true, so we have already got some value from iterations of this 
             * array until whose arr[k] > pivot, so i has already moved from inital position.
             * thats why now swapping the very arr first value after j (j+1) with value of current index
             * so that values <= arr[k] are grouped together left side, while values > arr[k] on the right.
             */
            int swap_val = arr[k];
            arr[k] = arr[j+1];
            arr[j+1] = swap_val;
            // as both values are swapped, thats why incrementing values for both i and j
            i = k;
            j++;

            continue;
        }

        /**
         * as if above cond is not executed and loop is not continued, therefore, now arr[k] > pivot
         * in this case no swap is needed, niether setting j values
         * setting i = k; that would fulfill all algorithmic conditionals along with the covering of its
         * respective edge cases.
         */
        i = k;
    }

    /**
     * now swapping the m value (m = j) if j has moved rightside in array, therefore values on left handside
     * of arr[m] <= pivot, while values on the right handside of array > pivot
     */
    if (j > l)
    {
        int temp_val = arr[j];
        arr[j] = pivot;
        arr[l] = temp_val;
    }

    // setting value of pointer m to j
    *m = j;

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