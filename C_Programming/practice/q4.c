#include <stdio.h>
int numd(int n)
{
    int count = 0;
    while (n > 0)
    {
        count++;
        n = n / 10;
    }
    return count;
}
int sumd(int n)
{
    int sum = 0;
    while (n > 0)
    {
        int d = n % 10;
        sum += d;
        n = n / 10;
    }
    return sum;
}
int reverse(int n)
{
    int rev = 0;
    while (n > 0)
    {
        int d = n % 10;
        rev = rev * 10 + d;
        n = n / 10;
    }
    return rev;
}

int main()
{
    int n;
    printf("Enter the number : ");
    scanf("%d", &n);
    printf("The num of digits is : %d\n", numd(n));
    printf("The sum of digits is : %d\n", sumd(n));
    printf("Reverse of number is : %d\n", reverse(n));
    return 0;
}