#include <stdio.h>
int hcf(int a, int b)
{
    int min, hcf;
    if (a == 0)
        return b;
    if (b == 0)
        return a;
    if (a < b)
        min = a;
    else
        min = b;
    for (int i = min; i > 0; i--)
    {
        if (a % i == 0 && b % i == 0)
            hcf = i;
        break;
    }
    return hcf;
}
int main()
{
    int a, b;
    printf("Enter 1st number:");
    scanf("%d", &a);
    printf("Enter 2nd number:");
    scanf("%d", &b);
    printf("GCD of %d and %d is %d\n", a, b, hcf(a, b));
    return 0;
}