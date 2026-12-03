#include "cs50.h"
#include <stdio.h>
#include <string.h>

// Max number of candidates
#define MAX 9

// preferences[i][j] is number of voters who prefer i over j
int preferences[MAX][MAX];

// locked[i][j] means i is locked in over j
bool locked[MAX][MAX];

// Each pair has a winner, loser
typedef struct
{
    int winner;
    int loser;
} pair;

typedef struct
{
    int head;
    int tail;
} Node;

// Array of candidates
string candidates[MAX];
pair pairs[MAX * (MAX - 1) / 2];

int pair_count;
int candidate_count;

// Function prototypes
bool vote(int rank, string name, int ranks[]);
void record_preferences(int ranks[]);
void add_pairs(void);
void sort_pairs(void);
void lock_pairs(void);
void print_winner(void);

// helper functions
void calculate_diff_arr(int diff_arr[]);
int reverse_quick_sort_pairs(int diff_arr[], int l, int r);
int partition(int diff_arr[],  int l, int r, int *m);
bool is_path(int current, int target, bool visited[]);

int main(int argc, string argv[])
{
    // Check for invalid usage
    if (argc < 2)
    {
        printf("Usage: tideman [candidate ...]\n");
        return 1;
    }

    // Populate array of candidates
    candidate_count = argc - 1;
    if (candidate_count > MAX)
    {
        printf("Maximum number of candidates is %i\n", MAX);
        return 2;
    }
    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i] = argv[i + 1];
    }

    // Clear graph of locked in pairs
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = 0; j < candidate_count; j++)
        {
            locked[i][j] = false;
        }
    }

    pair_count = 0;
    int voter_count = get_int("Number of voters: ");

    // Query for votes
    for (int i = 0; i < voter_count; i++)
    {
        // ranks[i] is voter's ith preference
        int ranks[candidate_count];

        // Query for each rank
        for (int j = 0; j < candidate_count; j++)
        {
            string name = get_string("Rank %i: ", j + 1);

            if (!vote(j, name, ranks))
            {
                printf("Invalid vote.\n");
                return 3;
            }
        }

        record_preferences(ranks);

        printf("\n");
    }

    add_pairs();
    sort_pairs();
    lock_pairs();
    print_winner();
    return 0;
}

// Update ranks given a new vote
bool vote(int rank, string name, int ranks[])
{
    for (int i = 0; i < candidate_count; i++)
    {
        if (strcmp(candidates[i], name) == 0)
        {
            ranks[rank] = i;
            return true;
        }
    }
    return false;
}

// Update preferences given one voter's ranks
void record_preferences(int ranks[])
{
    for (int i = 0; i < (candidate_count - 1); i++)
    {
        for (int j = i + 1; j < candidate_count; j++)
        {
            preferences[ranks[i]][ranks[j]]++;
        }
    }
    return;
}

// Record pairs of candidates where one is preferred over the other
void add_pairs(void)
{
    pair_count = 0;
    for (int i = 0; i < (candidate_count - 1); i++)
    {
        for (int j = i + 1; j < candidate_count; j++)
        {
            int curr_totals = preferences[i][j];
            int opp_totals = preferences[j][i];

            if (curr_totals > opp_totals)
            {
                pairs[pair_count].winner = i;
                pairs[pair_count].loser = j;
                pair_count++;
            }
            else if (opp_totals > curr_totals)
            {
                pairs[pair_count].winner = j;
                pairs[pair_count].loser = i;
                pair_count++;
            }
        }
    }
    return;
}

// Sort pairs in decreasing order by strength of victory
void sort_pairs(void)
{
    int diff_arr[pair_count];
    calculate_diff_arr(diff_arr);

    // reverse sorting pairs array using quick sort
    reverse_quick_sort_pairs(diff_arr, 0, pair_count - 1);

    return;
}

// Lock pairs into the candidate graph in order, without creating cycles
void lock_pairs(void)
{
    for (int i = 0; i < pair_count; i++)
    {
        int winner = pairs[i].winner;
        int loser = pairs[i].loser;

        bool visited[candidate_count];

        for (int j = 0; j < candidate_count; j++)
        {
            visited[j] = false;
        }

        // Check whether loser can already reach winner
        if (!is_path(loser, winner, visited))
        {
            locked[winner][loser] = true;
        }
    }
}

// Print the winner of the election
void print_winner(void)
{
    int winner = 0;

    for (int i = 0; i < candidate_count; i++)
    {
        int is_source = 1;

        for (int j = 0; j < candidate_count; j++)
        {
            if (locked[j][i])
            {
                is_source = 0;
                break;
            }
        }

        if (!is_source)
        {
            continue;
        }

        // as if the loop is not continued, so its the graph source
        winner = i;
        break;
    }

    printf("%s\n", candidates[winner]);

    return;
}

void calculate_diff_arr(int diff_arr[])
{
    for (int i = 0; i < pair_count; i++)
    {
        int win_ind = pairs[i].winner;
        int los_ind = pairs[i].loser;

        diff_arr[i] = preferences[win_ind][los_ind] - preferences[los_ind][win_ind];
    }
}

int reverse_quick_sort_pairs(int diff_arr[], int l, int r)
{
    // returning if only 1 element is left or obtained initially
    if (l >= r)
    {
        return 0;
    }

    /**
     * calling the partition function which would returning m, such that
     * k is index iterating through l to r, A[k] >= A[m], when k < m
     * and A[k] < A[m], when k > m
    */
    int m;
    partition(diff_arr, l, r, &m);

    int first_rec_r = m;

    if (first_rec_r > 0)
    {
        first_rec_r--;
    }

    // calling the quick sort recursively for left and right half
    reverse_quick_sort_pairs(diff_arr, l, first_rec_r);
    reverse_quick_sort_pairs(diff_arr, m + 1, r);

    return 0;
}

int partition(int diff_arr[],  int l, int r, int *m)
{
    /**
     * now the "j" would represent last index of all elements whose value would be greater than or equal to
     * pivot while "i" would be last index of all elements whose value would be lesser than pivot
     * while iterating through array from indexes "l + 1" to "r". we are taking arr[l] as pivot.
     * initial values of i and j would also be equal to l and would be incremented alongside iteration.
    */
    int pivot = diff_arr[l];

    // setting the pairs pivot to its lth index value
    pair pairs_pivot = pairs[l];

    int i = l, j = l;

    for (int k = l + 1; k <= r; k++)
    {
        if (diff_arr[k] >= pivot)
        {
            if (i == l)
            {
                // as "i" is still == l, thats why all iteration were >= arr[k], so modify j value simply
                j = k;
                continue;
            }
            /**
             * as above cond is not true, so we have already got some value from iterations of this
             * array until whose arr[k] < pivot, so i has already moved from inital position.
             * thats why now swapping the very first arr value after j (j+1) with value of current index
             * so that values >= arr[k] are grouped together left side, while values < arr[k] on the right.
             */
            int swap_val = diff_arr[k];
            diff_arr[k] = diff_arr[j+1];
            diff_arr[j+1] = swap_val;

            // swapping the pairs value as well
            pair swap_pair_val = pairs[k];
            pairs[k] = pairs[j+1];
            pairs[j+1] = swap_pair_val;

            // as both values are swapped, thats why incrementing values for both i and j
            i = k;
            j++;

            continue;
        }

        /**
         * as if above cond is not executed and loop is not continued, therefore, now arr[k] < pivot
         * in this case no swap is needed, niether setting j values
         * setting i = k; that would fulfill all algorithmic conditionals along with the covering of its
         * respective edge cases.
         */
        i = k;
    }

    /**
     * now swapping the m value (m = j) if j has moved rightside in array, therefore values on left handside
     * of arr[m] >= pivot, while values on the right handside of array < pivot
     */
    if (j > l)
    {
        int temp_val = diff_arr[j];
        diff_arr[j] = pivot;
        diff_arr[l] = temp_val;

        // swapping the pair m's index value as well
        pair temp_pair_val = pairs[j];
        pairs[j] = pairs_pivot;
        pairs[l] = temp_pair_val;
    }

    // setting value of pointer m to j
    *m = j;

    return 0;
}

bool is_path(int current, int target, bool visited[])
{
    // We reached the target
    if (current == target)
    {
        return true;
    }

    visited[current] = true;

    // Explore every locked outgoing edge
    for (int i = 0; i < candidate_count; i++)
    {
        if (locked[current][i] && !visited[i])
        {
            if (is_path(i, target, visited))
            {
                return true;
            }
        }
    }

    return false;
}
