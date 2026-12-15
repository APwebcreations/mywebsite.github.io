#include <stdio.h>
int main()
{
    char str[] = "Ayan kumar";
    int i;
    char ch;
    printf("Enter the index :");
    scanf("%d\n", &i);
    printf("Enter the character :");
    scanf("%c\n", &ch);
    int k = 0, size = 0;
    while (str[k] != '\0')
    {
        size++;
        k++;
    }
    for (size; size >= i; size--)
        str[size] = str[size - 1];
    str[i] = ch;
    printf("%s", str);
    return 0;
}