#include <stdio.h>
int prime(int n)
{
    int c = 0;
    for (int i = 1; i <= n; i++)
    {
        if (n % i == 0)
            c++;
    }
    if (c == 2)
        return 1;
    else
        return 0;
}
int main()
{
    int n;
    printf("Enter the number : ");
    scanf("%d", &n);
    while (1)
    {
        if (prime(n) == 1 && n % 4 == 1)
        {
            printf("%d\n", n);
            break;
        }
        n++;
    }
    return 0;
}