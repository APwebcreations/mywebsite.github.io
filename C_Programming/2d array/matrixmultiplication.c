#include <stdio.h>
int main()
{
    int m, n, p, q;
    printf("Enter the order of 1st matrix: ");
    scanf("%d %d", &m, &n);
    int A[m][n];
    printf("Enter the elements : \n");
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &A[i][j]);
        }
    }
    printf("Enter the order of 2nd matrix: ");
    scanf("%d %d", &p, &q);
    int B[p][q];
    printf("Enter the elements : \n");
    for (int i = 0; i < p; i++)
    {
        for (int j = 0; j < q; j++)
        {
            scanf("%d", &B[i][j]);
        }
    }
    if (n == p)
    {
        int C[m][q];
        for (int i = 0; i < m; i++)
        {
            // int sum = 0;
            for (int j = 0; j < q; j++)
            {
                C[i][j] = 0;
                for (int k = 0; k < n; k++)
                {
                    C[i][j] += A[i][k] * B[k][j];
                }
            }
        }
        printf("The resultant matrix is:\n");
        for (int i = 0; i < m; i++)
        {
            for (int j = 0; j < q; j++)
            {
                printf("%d ", C[i][j]);
            }
            printf("\n");
        }
    }
    else
        printf("Given matrices cannot be mupltiplied");
    return 0;
}