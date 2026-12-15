#include <stdio.h>
int main()
{
    int r, c;
    printf("Enter the number of rows:");
    scanf("%d", &r);
    printf("Enter the number of columns:");
    scanf("%d", &c);
    int arr[r][c];
    printf("Enter the elements:\n");
    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            scanf("%d", &arr[i][j]);
        }
    }
    int max = arr[0][0];
    int min = arr[0][0];
    int m, n;
    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            if (max < arr[i][j])
            {
                max = arr[i][j];
                m = i;
                n = j;
            }
            if (min > arr[i][j])
                min = arr[i][j];
        }
    }
    printf("the max element in the matrix is %d at (%d,%d)\n", max, m, n);
    printf("the min element of the matrix is %d\n", min);
    return 0;
}