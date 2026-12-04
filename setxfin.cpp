/* Test the interaction of setjmpx/longjmp and __finally.
 * setjmp does the obvious right thing and calls finally.
 * It uses the one shared runtime.
 * setjmpex is supposedly unsafe and just a context restore, skipping finally and destructors,
 * but in practise, is the same as regular setjmp/longmp.
 */
#include <setjmpex.h>
#include <stdio.h>

jmp_buf jb;

void test2_jmp()
{
  longjmp(jb,1);
}

void test2()
/* Split into multiple functions. */
{
  if (!_setjmpex(jb)) { /* or setjmp should be the same */
    printf("4setjmpex\n");
    __try {
      test2_jmp();
    } __finally {
      printf("5finally\n");
    }
  } else {
    printf("6longjmp\n");
  }
}

int main()
{
  if (!_setjmpex(jb)) { /* or setjmp should be the same */
    printf("1setjmpex\n");
    __try {
      longjmp(jb,1);
    } __finally {
      printf("2finally\n");
    }
  } else {
    printf("3longjmp\n");
  }
  test2();
}
