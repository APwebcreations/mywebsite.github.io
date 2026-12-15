#include <stdio.h>
int main()
{
    char num[10];
    printf("Enter the number : ");
    scanf("%s", num);
    int i = 0;
    int flag = 0;
    while (num[i] != '\0')
    {
        int j = i + 1;
        int c = 1;
        while (num[j] != '\0')
        {
            if (num[i] == num[j])
                c++;
            j++;
        }
        if (c > 1)
        {
            printf("digit %c appears %d times\n", num[i], c);
            flag = 1;
        }
        i++;
    }
    if (flag == 0)
        printf("No digit appears more than once\n");
    return 0;
}