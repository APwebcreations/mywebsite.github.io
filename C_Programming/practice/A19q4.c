#include <stdio.h>
typedef struct
{
    int rno;
    char name[20];
    int age;
    int marks[5];
} student;

void highestclass(student s[])
{
    int total = 0, max;
    for (int i = 0; i < 10; i++)
    {
        int sum = 0;
        for (int j = 0; j < 5; j++)
        {
            sum += s[i].marks[j];
        }
        if (sum > total)
        {
            total = sum;
            max = i;
        }
    }
    printf("Roll number having highest marks in the class is %d", s[max].rno);
}
int main()
{
    student students[10];
    for (int i = 0; i < 10; i++)
    {
        printf("Enter the details of student %d", i + 1);
        printf("Enter roll no : ");
        scanf("%d", &students[i].rno);
        printf("Enter name : ");
        scanf("%[^\n]", students[i].name);
        printf("Enter age : ");
        scanf(" %d", &students[i].age);
        printf("Enter marks in the five subjects : ");
        for (int j = 0; j < 5; j++)
            scanf("%d", &students[i].marks[j]);
    }
    highestclass(students);
    highestsub(students);
    return 0;
}