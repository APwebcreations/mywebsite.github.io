#include <stdio.h>
char *lastOccur(char *str, char c)
{
    int len = sizeof(str) / sizeof(*str);
    if (*str == '\0')
        return NULL;
}
int main()
{
    char str[100];
    printf("Input string :");
    scanf("%s", str);
    char ch;
    printf("last occur character : ");
    scanf(" %c", &ch);
    lastOccur(str, ch);
    printf("output : %s\n", str);
    return 0;
}