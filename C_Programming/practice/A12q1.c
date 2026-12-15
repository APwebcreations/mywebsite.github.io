#include <stdio.h>
void digitalroot(int n)
{
    int temp = n, sum;
    do
    {
        sum = 0;
        while (temp > 0)
        {
            int d = temp % 10;
            sum += d;
            temp /= 10;
        }
        temp = sum;
    } while (sum > 9);
    printf("%d\n", sum);
}
int main()
{
    int n;
    printf("Enter the number : ");
    scanf("%d", &n);
    digitalroot(n);
    return 0;
}