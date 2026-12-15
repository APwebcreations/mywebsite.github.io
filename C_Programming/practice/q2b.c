#include <stdio.h>
int sum(int i)
{
    if (i == 0)
        return i;
    return i + sum(i - 1);
}
int main()
{
    int n;
    printf("Enter the number n :");
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
    {
        printf("%d, ", sum(i));
    }
    return 0;
}