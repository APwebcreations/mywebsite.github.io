#include <stdio.h>
int main()
{
    int n;
    printf("Enter the number of rows : ");
    scanf("%d", &n);
    int k = 0;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j <= i; j++)
        {
            k++;
            if (k == 5)
            {
                k = 0;
            }
            printf("%d ", k);
        }
        printf("\n");
    }
    return 0;
}