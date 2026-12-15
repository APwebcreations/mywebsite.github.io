#include <stdio.h>
int maze(int n, int m)
{
    int rightways = 0, downways = 0;
    if (n == 1 && m == 1)
        return 1;
    if (n == 1)
        rightways += maze(n, m - 1);
    if (m == 1)
        downways += maze(n - 1, m);
    if (n > 1 && m > 1)
    {
        rightways += maze(n, m - 1);
        downways += maze(n - 1, m);
    }
    return rightways + downways;
}
int main()
{
    int n, m;
    printf("Enter no of rows");
    scanf("%d", &n);
    printf("Enter no of columns");
    scanf("%d", &m);
    printf("%d\n", maze(n, m));
    return 0;
}