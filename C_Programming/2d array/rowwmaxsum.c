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
    int maxsum = 0;
    int sum, k;
    for (int i = 0; i < r; i++)
    {
        sum = 0;
        for (int j = 0; j < c; j++)
        {
            sum += arr[i][j];
        }
        if (sum > maxsum)
        {
            maxsum = sum;
            k = i;
        }
    }
    printf("row %d has the maximum sum i.e. %d \n", k, maxsum);
    return 0;
}