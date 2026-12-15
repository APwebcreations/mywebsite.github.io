#include <stdio.h>
double fac(int n)
{
    if (n <= 1)
        return 1.0;
    return n * fac(n - 1);
}
double power(int a, int p)
{
    if (p == 0)
        return 1.0;
    return a * power(a, p - 1);
}
double sinx(int x, int n)
{
    double sum = 0.0;
    for (int i = 1; i <= n; i++)
    {
        double term = power(x, 2 * i - 1) / fac(2 * i - 1);
        if (i % 2 != 0)
            sum = sum + term;
        else
            sum = sum - term;
    }
    return sum;
}
int main()
{
    int x, n;
    printf("Enter the value of x : ");
    scanf("%d", &x);
    printf("Enter the value of n : ");
    scanf("%d", &n);
    printf("%.5f\n", sinx(x, n));
    return 0;
}