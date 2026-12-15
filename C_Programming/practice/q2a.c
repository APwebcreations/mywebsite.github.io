#include <stdio.h>
int main()
{
    char ch;
    int arr[50];
    int i = 0;
    do
    {
        printf("Enter the 5 digit code : ");
        int n;
        scanf("%d", &arr[i]);
        i++;
        printf("Want to enter another number (Y/N) : ");
        scanf(" %c", &ch);
    } while (ch == 'Y' || ch == 'y');
    for (int j = 0; j < i; j++)
    {
        int n = arr[j];
        int sum = 0;
        while (n > 0)
        {
            int d = n % 10;
            sum += d;
            n = n / 10;
        }
        int D = sum % 10;
        int res = 0;
        for (int k = 0; k < 5; k++)
        {
            res = res * 10 + D;
        }
        printf("%d\n", res);
    }
    return 0;
}