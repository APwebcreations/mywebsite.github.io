#include <stdio.h>
int main()
{
    int n;
    printf("Enter the order of the square matrix : ");
    scanf("%d", &n);
    int arr[n][n];
    printf("Enter the elements of the matrix :\n");
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &arr[i][j]);
        }
    }
    int sd = 0, sad = 0;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (i == j)
            {
                sd += arr[i][j];
            }
            if (i + j == n - 1)
            {
                sad += arr[i][j];
            }
        }
    }
    printf("Sum of main diagonal elements of the matrix is : %d\n", sd);
    printf("Sum of anti diagonal elements of the matrix is : %d\n", sad);
    return 0;
}