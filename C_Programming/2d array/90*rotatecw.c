#include <stdio.h>
int main()
{
    int n;
    printf("Enter the order of the matrix: ");
    scanf("%d", &n);
    int arr[n][n];
    printf("Enter the elements : ");
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &arr[i][j]);
        }
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = i; j < n; j++)
        {
            int temp = arr[i][j];
            arr[i][j] = arr[j][i];
            arr[j][i] = temp;
        }
    }

    for (int i = 0; i < n; i++)
    {
        for (int k = 0, j = n - 1; k < j; k++, j--)
        {
            int temp = arr[i][k];
            arr[i][k] = arr[i][j];
            arr[i][j] = temp;
        }
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }
    return 0;
}