#include <stdio.h>
void nonrep(char str[])
{
    int i = 0;

    while (str[i] != '\0')
    {
        int flag = 0;
        int j = i + 1;
        while (str[j] != '\0')
        {
            if (str[i] == str[j])
                flag = 1;
            j++;
        }
        if (flag != 1)
        {
            printf("%c\n", str[i]);
            break;
        }

        i++;
    }
}
int main()
{
    char str[50];
    printf("Enter the string : ");
    scanf("%49[^\n]", str);
    nonrep(str);
    return 0;
}