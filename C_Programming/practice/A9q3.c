#include <stdio.h>
int isPrime(int x)
{
    int c = 0;
    for (int i = 1; i <= x; i++)
    {
        if (x % i == 0)
            c++;
    }
    if (c == 2)
        return 1;
    else
        return 0;
}
void print_a(int n)
{
    for (int a = 1; a < n; a++)
    {
        if (isPrime(2 * a * a - 1))
            printf("%d ", a);
    }
}
int main()
{
    int n;
    printf("Enter the number: ");
    scanf("%d", &n);
    print_a(n);
    return 0;
}