#include <stdio.h>
int fac(int n)
{
    if (n <= 1)
        return 1;
    return n * fac(n - 1);
}
int main()
{
    int n;
    printf("Enter a non zero integer : ");
    scanf("%d", &n);
    if (n == 0)
    {
        printf("The number entered is zero\n");
        return 0;
    }
    else if (n > 0)
    {
        int sum = 0;
        for (int i = 1; i <= n; i++)
        {
            sum += fac(2 * i - 1);
        }
        printf("The sum is upto %d terms is : %d\n", n, sum);
        return 0;
    }
    else
    {
        n = n * (-1);
        int sum = 0;
        for (int i = 1; i <= n; i++)
        {
            sum += 3 * i - 2;
        }
        printf("The sum is upto %d terms is : %d\n", n, sum * (-1));
        return 0;
    }
}