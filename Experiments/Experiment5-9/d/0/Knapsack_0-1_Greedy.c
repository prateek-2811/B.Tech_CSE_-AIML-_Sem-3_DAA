#include <stdio.h>

int main() {
    int n, i, j, weight[20], profit[20], capacity;
    float ratio[20], total = 0;

    printf("Enter number of items: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++) {
        printf("Enter weight and profit: ");
        scanf("%d%d", &weight[i], &profit[i]);
        ratio[i] = (float)profit[i] / weight[i];
    }

    printf("Enter capacity: ");
    scanf("%d", &capacity);

    for(i = 0; i < n-1; i++)
        for(j = 0; j < n-i-1; j++)
            if(ratio[j] < ratio[j+1]) {
                float t = ratio[j];
                ratio[j] = ratio[j+1];
                ratio[j+1] = t;

                int x = weight[j];
                weight[j] = weight[j+1];
                weight[j+1] = x;

                x = profit[j];
                profit[j] = profit[j+1];
                profit[j+1] = x;
            }

    for(i = 0; i < n; i++) {
        if(weight[i] <= capacity) {
            capacity -= weight[i];
            total += profit[i];
        }
    }

    printf("Total profit = %.2f", total);

    return 0;
}