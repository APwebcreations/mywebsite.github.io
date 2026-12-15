#include <stdio.h>
void removeVowels(char *str)
{
    if (*str == '\0')
        return;
    if (*str == 'A' || *str == 'a' || *str == 'E' || *str == 'e' || *str == 'I' || *str == 'i' || *str == 'O' || *str == 'o' || *str == 'U' || *str == 'u')
    {
        char *ch = str;
        while (*ch != '\0')
        {
            *ch = *(ch + 1);
            ch++;
        }
        removeVowels(str);
    }
    else
        removeVowels(str + 1);
}
int main()
{
    char s[100];
    printf("Enter the string : ");
    scanf("%99[^\n]", s);

    removeVowels(s);
    printf("%s\n", s);
    return 0;
}