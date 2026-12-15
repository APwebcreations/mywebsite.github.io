#include <stdio.h>
int main()
{
    int by, py;
    printf("Enter the birth year and present year : ");
    scanf("%d %d", &by, &py);
    int c;
    if (by % 4 == 0 || by % 400 == 0 && by % 100 != 0)
    {
        c = (py - by) / 4;
        printf("%d times\n", c);
    }
    else
        printf("Birth year is incorrect\n");
    return 0;
}