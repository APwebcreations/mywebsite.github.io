#include <stdio.h>
int power(int a, int p)
{
    if (p == 0)
        return 1;
    return a * power(a, p - 1);
}
int main()
{
    int n;
    printf("Enter the number : ");
    scanf("%d", &n);
    int i = 0;
    while (n > power(2, i))
    {
        i++;
    }
    printf("%d %d ", i - 1, i);
    return 0;
}