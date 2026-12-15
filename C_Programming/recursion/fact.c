#include <stdio.h>
int fact(int n)
{
    if (n == 1 || n == 0)
        return 1;
    return n * fact(n - 1);
}
int main()
{
    int n;
    printf("Enter a num");
    scanf("%d", &n);
    printf("fact of n is : %d", fact(n));
    return 0;
}