#include <stdio.h>

int binarySearchRecursive(int arr[], int low, int high, int key)
{
    if (low > high)
    {
        return -1;
    }

    int mid = (low + high) / 2;

    if (arr[mid] == key)
    {
        return mid;
    }
    else if (key > arr[mid])
    {
        return binarySearchRecursive(arr, mid + 1, high, key);
    }
    else
    {
        return binarySearchRecursive(arr, low, mid - 1, key);
    }
}

int main()
{
    int arr[] = {10, 20, 30, 40, 50, 60, 70};
    int n = 7;
    int key;

    printf("Enter element to search: ");
    scanf("%d", &key);

    int result = binarySearchRecursive(arr, 0, n - 1, key);

    if (result != -1)
        printf("Element found at index %d\n", result);
    else
        printf("Element not found\n");

    return 0;
}
