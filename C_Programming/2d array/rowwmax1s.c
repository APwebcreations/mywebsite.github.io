#include <stdio.h>
int main()
{
    int r, c;
    printf("Enter the number of rows:");
    scanf("%d", &r);
    printf("Enter the number of columns:");
    scanf("%d", &c);
    int arr[r][c];
    printf("Enter the elements (0/1) only :\n");
    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            scanf("%d", &arr[i][j]);
        }
    }
    int max = 0;
    int count, k;
    for (int i = 0; i < r; i++)
    {
        count = 0;
        for (int j = 0; j < c; j++)
        {
            if (arr[i][j] == 1)
                count++;
        }
        if (count > max)
        {
            max = count;
            k = i;
        }
    }
    printf("row %d has the maximum 1's i.e. %d \n", k, max);
    return 0;
}