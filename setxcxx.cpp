/* Test the interaction of setjmp/longjmp and C++ destructors.
 * On Windows, there is only one runtime and it does the obvious thing.
 * Longjmp runs destructors.
 * setjmpex is supposedly unsafe and just a context restore, skipping finally and destructors,
 * but in practise, is the same as regular setjmp/longmp.
 */
#include <setjmpex.h>
#include <stdio.h>

jmp_buf jb;

int main()
{
  if (!_setjmpex(jb)) { /* or setjmp should be the same */
    printf("1_setjmpex\n");
    struct A{~A(){printf("2destructor\n");}}a;
    longjmp(jb,1);
  } else {
    printf("3longjmp\n");
  }
}
