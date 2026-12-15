#include <stdio.h>
void minmax(int arr[], int size)
{
    int min = arr[0];
    int max = arr[0];
    for (int i = 0; i < size; i++)
    {
        if (min > arr[i])
            min = arr[i];
        if (max < arr[i])
            max = arr[i];
    }
    printf("Largest number is : %d\n", max);
    printf("Smallest number is : %d\n", min);
    return;
}
void reverse(int *ptr, int size)
{
    for (int i = 0, j = size - 1; i < j; i++, j--)
    {
        int temp = ptr[i];
        ptr[i] = ptr[j];
        ptr[j] = temp;
    }
    for (int i = 0; i < size; i++)
    {
        printf("%d ", ptr[i]);
    }
    printf("\n");
    return;
}
int main()
{
    int size;
    printf("Enter the size of the array : ");
    scanf("%d", &size);
    int arr[size];
    for (int i = 0; i < size; i++)
    {
        scanf("%d", &arr[i]);
    }

    while (1)
    {
        int choice;
        printf("Enter the choice : ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            minmax(arr, size);
            break;
        case 2:
            reverse(arr, size);
            break;
        case 3:
            return 0;
        }
    }
}