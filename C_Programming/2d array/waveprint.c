#include <stdio.h>
int main()
{
    int n;
    printf("Enter the order of the matrix: ");
    scanf("%d", &n);
    int arr[n][n];
    printf("Enter the elements : \n");
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &arr[i][j]);
        }
    }
    printf("\n");
    for (int i = 0; i < n; i++)
    {
        if (i % 2 == 0)
        {
            for (int j = 0; j < n; j++)
            {
                printf("%d ", arr[i][j]);
            }
            printf("\n");
        }
        else
        {
            for (int j = n - 1; j >= 0; j--)
            {
                printf("%d ", arr[i][j]);
            }
            printf("\n");
        }
    }
    return 0;
}