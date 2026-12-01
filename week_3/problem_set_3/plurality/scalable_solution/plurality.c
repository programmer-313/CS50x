#include "cs50.h"
#include <stdio.h>
#include <string.h>

// defining the custom Candidate Data Type
typedef struct 
{
    char *name;
    int total_votes;
} Candidate;

// defining the default Max Candidates allowed inside the constant 
const int MAX_CANDIDATES = 9;

// declaring the functions
int input_validation(int argc);
void assign_candidates(char *cand_names[], int argc, Candidate candidates[]);
void get_total_voters(int *total_voters);
void take_public_votes(int total_voters, Candidate candidates[], int total_candidates);
void compute_max_votes_and_total_winners(Candidate candidates[], int total_candidates, int *max_total_votes, int *total_winners);
void store_winners_indexes(Candidate candidates[], int total_candidates, int max_total_votes, int winners_arr[]);
void declare_poling_results(Candidate candidates[], int winners_arr[], int total_winners);

int main(int argc, char *cand_names[])
{
    // firtsly validating the input
    if (input_validation(argc) == 1)
    {
        return 0;
    }

    const int total_candidates = argc - 1;

    Candidate candidates[total_candidates];

    // assigning the candidates with default values 
    assign_candidates(cand_names, argc, candidates);

    // getting in the total no of voters
    int total_voters = 0;
    get_total_voters(&total_voters);

    // taking in public votes and storing the results
    take_public_votes(total_voters, candidates, total_candidates);

    // computing max total votes and total how many candidates did got those exact no of votes
    int max_total_votes;
    int total_winners;

    compute_max_votes_and_total_winners(candidates, total_candidates, &max_total_votes, &total_winners);

    // storing the indexes of all winner candidates inside an array
    int winners_arr[total_winners];

    store_winners_indexes(candidates, total_candidates, max_total_votes, winners_arr);

    // now declaring the poling results using indexes of winners_arr
    declare_poling_results(candidates, winners_arr, total_winners);

    return 0;
}

int input_validation(int argc)
{
    if (argc == 1)
    {
        printf("Usage: plurality [candidate ...]\n");
        return 1;
    }
    else if (argc >= (MAX_CANDIDATES + 1))
    {
        printf("Max %d candidates can only be nominated for voting.\n", MAX_CANDIDATES);
        return 1;
    }

    return 0;
}

void assign_candidates(char *cand_names[], int argc, Candidate candidates[])
{
    for (int i = 1, cand_ind = 0; i < argc ; i++, cand_ind++)
    {
        candidates[cand_ind].name  = cand_names[i];
        candidates[cand_ind].total_votes = 0;
    }
}

void get_total_voters(int *total_voters)
{
    do
    {
        *total_voters = get_int("Number of voters: ");
    } while (*total_voters < 1);
}

void take_public_votes(int total_voters, Candidate candidates[], int total_candidates)
{
    for (int i = 0; i < total_voters; i++)
    {
        char *vote = get_string("Vote: ");
        int is_vote_valid = 0;

        // now comparing the input name with name of all candidates and incrementing the results
        for (int j = 0; j < total_candidates; j++)
        {
            if (strcmp(vote, candidates[j].name) == 0)
            {
                candidates[j].total_votes++;
                is_vote_valid = 1;
                break;
            }
        }

        if (is_vote_valid == 0)
        {
            printf("Invalid vote.\n");
        }
    }
}

void compute_max_votes_and_total_winners(Candidate candidates[], int total_candidates, int *max_total_votes, int *total_winners)
{
    *max_total_votes = candidates[0].total_votes;
    *total_winners = 1;

    for (int i = 1; i < total_candidates; i++)
    {
        if (candidates[i].total_votes > *max_total_votes)
        {
            *max_total_votes = candidates[i].total_votes;
            *total_winners = 1;
        }
        else if (candidates[i].total_votes == *max_total_votes)
        {
            *total_winners = *total_winners + 1;
        }
    }
}

void store_winners_indexes(Candidate candidates[], int total_candidates, int max_total_votes, int winners_arr[])
{
    for (int i = 0, win_ind = 0; i < total_candidates; i++)
    {
        if (candidates[i].total_votes == max_total_votes)
        {
            winners_arr[win_ind] = i;
            win_ind++;
        }
    }
}

void declare_poling_results(Candidate candidates[], int winners_arr[], int total_winners)
{
    for (int i = 0; i < total_winners; i++)
    {
        printf("%s\n", candidates[winners_arr[i]].name);
    }
}
