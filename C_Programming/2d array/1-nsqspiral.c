#include <stdio.h>
int main()
{
    int n;
    printf("Enter the order of the matrix: ");
    scanf("%d", &n);
    int arr[n][n];
    int minr = 0, minc = 0, maxr = n - 1, maxc = n - 1, tne = n * n, count = 0;
    while (count < tne)
    {
        for (int j = minc; j <= maxc; j++)
        {
            count++;
            arr[minr][j] = count;
        }
        minr++;
        if (count >= tne)
            break;
        for (int i = minr; i <= maxr; i++)
        {
            count++;
            arr[i][maxc] = count;
        }
        maxc--;
        if (count >= tne)
            break;
        for (int j = maxc; j >= minc; j--)
        {
            count++;
            arr[maxr][j] = count;
        }
        maxr--;
        if (count >= tne)
            break;
        for (int i = maxr; i >= minr; i--)
        {
            count++;
            arr[i][minc] = count;
        }
        minc++;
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