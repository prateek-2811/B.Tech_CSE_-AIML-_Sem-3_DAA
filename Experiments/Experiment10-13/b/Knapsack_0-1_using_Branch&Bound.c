#include <stdio.h>

int n, capacity, w[20], p[20], maxProfit = 0;

int bound(int i, int weight, int profit) {
    int j;

    for(j = i; j < n; j++)
        profit += p[j];

    return profit;
}

void knapsack(int i, int weight, int profit) {
    if(weight > capacity)
        return;

    if(profit > maxProfit)
        maxProfit = profit;

    if(i == n || bound(i, weight, profit) <= maxProfit)
        return;

    knapsack(i+1, weight+w[i], profit+p[i]);
    knapsack(i+1, weight, profit);
}

int main() {
    int i;

    printf("Enter number of items: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++) {
        printf("Enter weight and profit: ");
        scanf("%d%d", &w[i], &p[i]);
    }

    printf("Enter capacity: ");
    scanf("%d", &capacity);

    knapsack(0, 0, 0);

    printf("Maximum profit = %d", maxProfit);

    return 0;
}