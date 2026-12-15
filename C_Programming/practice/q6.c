#include <stdio.h>
int fact(int n)
{
    if (n == 1 || n == 0)
        return 1;
    return n * fact(n - 1);
}
int strongnum(int n)
{
    int sum = 0, d;
    int k = n;
    while (n > 0)
    {
        d = n % 10;
        sum += fact(d);
        n = n / 10;
    }
    if (sum == k)
        return 1;
    else
        return 0;
}
void strongnums(int n)
{
    int x;
    for (int i = 1; i <= n; i++)
    {
        x = strongnum(i);
        if (x == 1)
            printf("%d\n", i);
    }
    return;
}
int main()
{
    int n;
    printf("Enter the range : ");
    scanf("%d", &n);
    strongnums(n);
    return 0;
}