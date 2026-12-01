#include <stdio.h>
#include "cs50.h"


void print_text_on_console(int n, char *text) {
    for (int i = 0; i < n; i++) {
        printf("%s", text);
    }
}

int get_text_count(void) {
    int n;

    while (true) {
        // while((c=getchar()) != '\n' && c != EOF);
        n = get_int("How many times u wanna text on console? ");

        if (!(n < 0)) {
            break;
        }
        else {
            printf("Dont freak out, provide the correct no of times u wanna see this damn text... \n");
            continue;
        }
    }
    return n;
}


int main(void) {
    char text[50];
    printf("What text u wanna see on console? ");
    fgets(text, sizeof(text), stdin);


    int count = get_text_count();
    
    print_text_on_console(count, text);
}

