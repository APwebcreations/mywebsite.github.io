#include <stdio.h>
#include <stdlib.h>
int main()
{
    FILE *fp;
    int roll, i;
    char name[50];
    float cgpa;
    fp = fopen("students.txt", "w");
    for (i = 0; i < 3; i++)
    {
        printf("Student %d (Roll Name Cgpa):", i + 1);
        scanf("%d %s %f", &roll, name, &cgpa);
        fprintf(fp, "%d %s %f", roll, name, cgpa);
    }
    fclose(fp);
    return 0;
}