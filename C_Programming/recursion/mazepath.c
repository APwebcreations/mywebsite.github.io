#include <stdio.h>
int maze(int x, int y, int n, int m)
{
    int rightways = 0, downways = 0;
    if (y == m && x == n)
        return 1;
    if (y == m)
        downways += maze(x + 1, y, n, m);
    if (x == n)
        rightways += maze(x, y + 1, n, m);
    if (y < m && x < n)
    {
        downways += maze(x + 1, y, n, m);
        rightways += maze(x, y + 1, n, m);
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
    printf("%d\n", maze(1, 1, n, m));
    return 0;
}