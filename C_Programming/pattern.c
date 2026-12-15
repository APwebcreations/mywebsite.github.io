#include <stdio.h>
int main()
{
    int n, N;
    printf("Enter the number n (odd) : ");
    scanf("%d", &n);
    printf("Enter the number to fill the shape : ");
    scanf("%d", &N);
    for (int i = 0; i < n / 2; i++)
    {
        for (int j = n / 2; j > i; j--)
            printf("* ");
        for (int j = 0; j < 2 * i + 1; j++)
            printf("  ");
        for (int j = n / 2; j > i; j--)
            printf("* ");
        printf("\n");
    }
    for (int i = 0; i < n / 2; i++)
    {
        for (int j = 0; j <= i; j++)
            printf("* ");
        for (int j = 0; j < n - 2 * (i + 1); j++)
            printf("  ");
        for (int j = 0; j <= i; j++)
            printf("* ");
        printf("\n");
    }
    return 0;
}