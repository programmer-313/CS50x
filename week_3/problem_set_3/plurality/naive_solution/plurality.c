#include "cs50.h"
#include <stdio.h>
#include <string.h>

// Max number of candidates
#define MAX 9

// Candidates have name and vote count
typedef struct
{
    string name;
    int votes;
} candidate;

// Array of candidates
candidate candidates[MAX];

// Number of candidates
int candidate_count;

// Function prototypes
bool vote(string name);
void print_winner(void);

//helper functions
void compute_max_votes_and_total_winners(int total_candidates, int *max_total_votes, int *total_winners);
void store_winners_indexes(int total_candidates, int max_total_votes, int winners_arr[]);
void declare_poling_results(int winners_arr[], int total_winners);

int main(int argc, string argv[])
{
    // Check for invalid usage
    if (argc < 2)
    {
        printf("Usage: plurality [candidate ...]\n");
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
        candidates[i].name = argv[i + 1];
        candidates[i].votes = 0;
    }

    int voter_count = get_int("Number of voters: ");

    // Loop over all voters
    for (int i = 0; i < voter_count; i++)
    {
        string name = get_string("Vote: ");

        // Check for invalid vote
        if (!vote(name))
        {
            printf("Invalid vote.\n");
        }
    }

    // Display winner of election
    print_winner();
}

// Update vote totals given a new vote
bool vote(string name)
{
    for (int i = 0; i < candidate_count; i++)
    {
        if (strcmp(name, candidates[i].name) == 0)
        {
            candidates[i].votes++;
            return true;
        }
    }

    return false;
}

// Print the winner (or winners) of the election
void print_winner(void)
{
    int max_total_votes;
    int total_winners;

    compute_max_votes_and_total_winners(candidate_count, &max_total_votes, &total_winners);

    int winners_arr[total_winners];

    store_winners_indexes(candidate_count, max_total_votes, winners_arr);

    declare_poling_results(winners_arr, total_winners);

    return;
}

// helper functions
void compute_max_votes_and_total_winners(int total_candidates, int *max_total_votes, int *total_winners)
{
    *max_total_votes = candidates[0].votes;
    *total_winners = 1;

    for (int i = 1; i < total_candidates; i++)
    {
        if (candidates[i].votes > *max_total_votes)
        {
            *max_total_votes = candidates[i].votes;
            *total_winners = 1;
        }
        else if (candidates[i].votes == *max_total_votes)
        {
            *total_winners = *total_winners + 1;
        }
    }
}

void store_winners_indexes(int total_candidates, int max_total_votes, int winners_arr[])
{
    for (int i = 0, win_ind = 0; i < total_candidates; i++)
    {
        if (candidates[i].votes == max_total_votes)
        {
            winners_arr[win_ind] = i;
            win_ind++;
        }
    }
}

void declare_poling_results(int winners_arr[], int total_winners)
{
    for (int i = 0; i < total_winners; i++)
    {
        printf("%s\n", candidates[winners_arr[i]].name);
    }
}
