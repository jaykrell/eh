/* Test the interaction of C++ exceptions and __finally.
* C++ exceptions are expected to run __finally blocks.
* This test passes.
*/
#include <stdio.h>

void Throw(){throw 0;}

void test2_fin()
{
    __try {
        printf("5throw\n");
        Throw();
    }__finally {
        printf("6fin\n");
    }
}

void test2()
/* With catch instead of except, and (necessarily) multiple functions. */
{
    try {
        test2_fin();
    } catch(int) {
        printf("7catch\n");
    }
}

int main()
{
    __try {
        __try {
            printf("1throw\n");
            Throw();
        } __finally {
            printf("3fin\n");
        }
    } __except(printf("2filter\n")) {
        printf("4except\n");
    }
    test2();
}
