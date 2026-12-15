#include <stdio.h>
typedef struct
{
    char title[50];
    char author[20];
    int ISBN;
    int price;
} book;
int main()
{
    book books[100];
    char ch;
    int i = 0;
    do
    {
        printf("Enter the details of book %d \n", i + 1);
        printf("Enter title : ");
        scanf(" %99[^\n]", books[i].title);
        printf("Enter author's name : ");
        scanf(" %[^\n]s", books[i].author);
        printf("Enter ISBN number : ");
        scanf(" %d", &books[i].ISBN);
        printf("Enter price : ");
        scanf("%d", &books[i].price);
        i++;
        printf("Want to add another book (Y/N) : ");
        scanf(" %c", &ch);
        printf("\n");
    } while (ch == 'Y' || ch == 'y');
    return 0;
}