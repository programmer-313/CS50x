#include <stdio.h>

// main can only take 2 arguments with specified data types (first is arguments count and second is arguments vector/array)
// however variable names can vary but their data types must remain the same, if >2 args are passed, the garbage data or value from cpu slot 
// would be returned into function for those parameters
int main(int argc, char *argv[])
{
    if (argc >= 2)
    {
        printf("Hello, %s\n", argv[1]);
    }
    else
    {
        printf("Hello world");
    }
    return 0;
}
