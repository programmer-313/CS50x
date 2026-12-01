#include "cs50.h"
#include <stdio.h>
#include <string.h>

// its the convention to name the new data types capitalized
typedef struct
{
    char *name;
    char *number;
} Person;

int main(void)
{
    Person people[4];
    
    people[0].name = "Ahmed";
    people[0].number = "+1234567890";

    people[1].name = "Ali";
    people[1].number = "+1234567890";

    people[2].name = "John";
    people[2].number = "+1234567890";

    people[3].name = "Akbar";
    people[3].number = "+1234567890";

    char *name = get_string("Name: ");

    for (int i = 0; i < 4; i++)
    {
        if (strcmp(people[i].name, name) == 0)
        {
            printf("Found %s\n", people[i].number);
            return 0;
        } 
    }

    printf("Not Found\n");
    return 1;
}
