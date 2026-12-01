#include <stdio.h>
#include "cs50.h"

int main(void) {
    printf("Good Bye world. :) \n");
    int age;
    float gpa;
    char grade;
    printf("Enter your age: ");
    scanf("%d", &age);
    
    printf("Enter your gpa: ");
    scanf("%f", &gpa);

    printf("Enter your grade: ");
    scanf(" %c", &grade);

    printf("You age is %d, and %.2f GPA. U obtained %c Grade.", age, gpa, grade);
    getchar();
    // the more cleaner way to remove characters from memory buffer is using it in while loop
    char c;
    while ((c=getchar()) != '\n' && c!= EOF);

    char bio[100];
    printf("Ok! lets enter your short bio: ");
    fgets(bio, sizeof(bio), stdin);
    printf("Your bio is: %s", bio);

    while((c=getchar()) != '\n' && c != EOF);
    char name[70];
    printf("What's your name: ");
    fgets(name, sizeof(name), stdin);
    printf("Goodbye %s", name);
    return 0;
}
