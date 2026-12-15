#include <stdio.h>
int fact(int x)
{
    int fac = 1;
    for (int i = 2; i <= x; i++)
        fac = fac * i;
    return fac;
}
int com(int n, int r)
{
    int ncr = fact(n) / (fact(r) * fact(n - r));
    return ncr;
}
int main()
{
    int i, j, n, r;
    printf("Enter num of rows: \n");
    scanf("%d", &n);
    for (i = 0; i <= n; i++)
    {
        for (int k = 1; k <= n - i; k++)
            printf(" ");
        for (j = 0; j <= i; j++)
        {
            printf("%d ", com(i, j));
        }
        printf("\n");
    }

    return 0;
}