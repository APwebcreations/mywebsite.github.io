#include <stdio.h>
int f(int n)
{
    static int memo[10] = {0};
    if (n <= 1)
        return 1;
    if (memo[n] != 0)
        return memo[n];
    memo[n] = f(n - 1) + f(n - 2);
    return memo[n];
}
int main()
{
    int n;
    printf("Enter a num");
    scanf("%d", &n);
    printf("%d\n", f(n));
}