#include <stdio.h>
int main()
{
    int n;
    printf("Enter the number of rows : ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++)
    {
        for (int k = 2 * (n - 1 - i); k > 0; k--)
        {
            printf(" ");
        }
        for (int j = i; j >= 0; j--)
        {
            printf("%d ", j);
        }
        if (i > 0)
        {
            for (int j = 1; j <= i; j++)
            {
                printf("%d ", j);
            }
        }
        printf("\n");
    }
    return 0;
}