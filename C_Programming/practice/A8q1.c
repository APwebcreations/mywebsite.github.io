#include <stdio.h>
void happy(int n)
{
    int temp = n, sum;
    do
    {
        sum = 0;
        while (temp > 0)
        {
            int d = temp % 10;
            sum += d * d;
            temp /= 10;
        }
        temp = sum;
    } while (sum != 1 && temp > 9 || sum == 7);
    if (sum == 1)
        printf("True\n");
    else
        printf("False\n");
}
int main()
{
    int n;
    printf("enter the number : ");
    scanf("%d", &n);
    happy(n);
    return 0;
}