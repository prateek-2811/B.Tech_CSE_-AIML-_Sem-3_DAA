#include <stdio.h>

void minMax(int arr[], int low, int high, int *min, int *max)
{
    int mid;
    int min1, max1, min2, max2;

    if (low == high)
    {
        *min = arr[low];
        *max = arr[low];
        return;
    }

    mid = (low + high) / 2;

    minMax(arr, low, mid, &min1, &max1);
    minMax(arr, mid + 1, high, &min2, &max2);

    if (min1 < min2)
        *min = min1;
    else
        *min = min2;

    if (max1 > max2)
        *max = max1;
    else
        *max = max2;
}

int main()
{
    int arr[100], n;
    int min, max;
    int i;

    printf("Enter the number of elements: ");
    scanf("%d", &n);

    printf("Enter the elements:\n");

    for (i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    minMax(arr, 0, n - 1, &min, &max);

    printf("Minimum = %d\n", min);
    printf("Maximum = %d\n", max);

    return 0;
}