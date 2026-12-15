#include <stdio.h>
int isFibonacci(int n)
{
    int a = 0, b = 1, next = 0;
    while (b < n)
    {
        next = a + b;
        a = b;
        b = next;
    }
    return n == 0 || b == n;
}
int isPrime(int n)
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
    char str[20];
    printf("Enter the number : ");
    scanf("%s", str);
    int i = 0;
    int sp = 0, snp = 0;
    while (str[i] != '\0')
    {
        if (isPrime(i + 1))
        {
            sp = sp + (str[i] - '0');
        }
        else
            snp = snp + (str[i] - '0');
        i++;
    }
    int diff;
    if (sp > snp)
        diff = sp - snp;
    else
        diff = snp - sp;
    if (isFibonacci(diff))
        printf("The difference is a fibonacci number\n");
    else
        printf("The difference is not a fibonacci number\n");
    return 0;
}