#include <stdio.h>
int main()
{
    char str[100];
    printf("Enter the string : ");
    scanf("%99[^\n]", str);
    printf("%c.", str[0]);
    int i = 1;
    while (str[i] != '\0')
    {
        if (str[i] == ' ')
            printf("%c.", str[i + 1]);
        i++;
    }
    return 0;
}