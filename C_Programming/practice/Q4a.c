#include <stdio.h>
typedef struct
{
    int date;
    int month;
    int year;
} DOB;

typedef struct
{
    int rollno;
    char name[50];
    int marks;
    DOB dob;
} student;
int isYounger(DOB a, DOB b)
{
    if (a.year != b.year)
        return a.year > b.year;
    if (a.month != b.month)
        return a.month > b.month;
    return a.date > b.date;
}
int main()
{
    int N;
    printf("Enter the number of students : ");
    scanf("%d", &N);
    student arr[N];
    for (int i = 0; i < N; i++)
    {
        printf("Enter name of student %d : \n", i + 1);
        scanf("%s", arr[i].name);
        printf("Enter rollno of student %d : \n", i + 1);
        scanf("%d", &arr[i].rollno);
        printf("Enter marks of student %d : \n", i + 1);
        scanf(" %d", &arr[i].marks);
        printf("Enter DOB of student %d in (dd mm yyyy): \n", i + 1);
        scanf(" %d %d %d", &arr[i].dob.date, &arr[i].dob.month, &arr[i].dob.year);
    }
    int i = 0;
    while (i < N - 1)
    {
        student temp;
        for (int j = 0; j < N - 1 - i; j++)
        {
            if (arr[j].marks < arr[j + 1].marks)
            {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
        i++;
    }
    int youngest = 0;
    for (int i = 1; i < N; i++)
    {
        if (isYounger(arr[i].dob, arr[youngest].dob))
            youngest = i;
    }
    printf("\n Students details in decreasing order of marks\n");
    for (int i = 0; i < N; i++)
    {
        printf("Name : %s\n", arr[i].name);
        printf("Roll no : %d\n", arr[i].rollno);
        printf("Marks : %d\n", arr[i].marks);
        printf("DOB : %d %d %d\n\n", arr[i].dob.date, arr[i].dob.month, arr[i].dob.year);
    }
    printf("\nDetails of the youngest student\n");
    printf("Name : %s\n", arr[youngest].name);
    printf("Roll no : %d\n", arr[youngest].rollno);
    printf("Marks : %d\n", arr[youngest].marks);
    printf("DOB : %d %d %d\n", arr[youngest].dob.date, arr[youngest].dob.month, arr[youngest].dob.year);
    return 0;
}