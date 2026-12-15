#include <stdio.h>
void merge(int a[], int b[], int la, int lb)
{
    int lc = la + lb;
    int c[lc];
    for (int i = 0; i < la; i++)
    {
        c[i] = a[i];
    }
    for (int i = la; i < lc; i++)
    {
        c[i] = b[i - la];
    }
    for (int i = 0; i < lc - 1; i++)
    {
        for (int j = 0; j < lc - i - 1; j++)
        {
            if (c[j] > c[j + 1])
            {
                int temp = c[j];
                c[j] = c[j + 1];
                c[j + 1] = temp;
            }
        }
    }
    printf("The merged array C in asc order is : ");
    for (int i = 0; i < lc; i++)
    {
        printf("%d ", c[i]);
    }
}
int main()
{
    int a[50];
    int b[50];
    printf("Enter the elements of array A in asc order (-1 to stop) : ");
    int la = 0;
    while (1)
    {
        int temp;
        scanf("%d", &temp);
        if (temp != -1)
        {
            a[la] = temp;
            la++;
        }
        else
            break;
    }
    printf("Enter the elements of array B in desc order (-1 to stop) : ");
    int lb = 0;
    while (1)
    {
        int temp;
        scanf("%d", &temp);
        if (temp != -1)
        {
            b[lb] = temp;
            lb++;
        }
        else
            break;
    }
    merge(a, b, la, lb);
    return 0;
}