#include <stdio.h>

double library_call(void);

int main(void)
{
    printf("%.12g\n", library_call());
    return 0;
}
