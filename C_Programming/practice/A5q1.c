#include <stdio.h>
int main()
{
    int n;
    printf("Enter the order of the square matrix : ");
    scanf("%d", &n);
    int arr[n][n];
    printf("Enter the elements of the matrix\n");
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &arr[i][j]);
        }
    }
    int flag = 1;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (arr[i][j] != arr[j][i])
                flag = 0;
        }
    }
    if (flag == 1)
        printf("It is a symmetric matrix\n");
    else
        printf("It is not a symmetric matrix\n");
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            int am;
            if (i > j)
            {
                am = (arr[i][j] + arr[j][i]) / 2;
                arr[i][j] = am;
                arr[j][i] = am;
            }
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