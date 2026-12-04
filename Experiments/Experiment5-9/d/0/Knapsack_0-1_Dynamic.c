#include <stdio.h>

int main() {
    int n, capacity, w[20], p[20], dp[20][100];
    int i, j;

    printf("Enter number of items: ");
    scanf("%d", &n);

    for(i = 1; i <= n; i++) {
        printf("Enter weight and profit: ");
        scanf("%d%d", &w[i], &p[i]);
    }

    printf("Enter capacity: ");
    scanf("%d", &capacity);

    for(i = 0; i <= n; i++) {
        for(j = 0; j <= capacity; j++) {
            if(i == 0 || j == 0)
                dp[i][j] = 0;

            else if(w[i] <= j) {
                int include = p[i] + dp[i-1][j-w[i]];
                int exclude = dp[i-1][j];

                dp[i][j] = include > exclude ? include : exclude;
            }
            else
                dp[i][j] = dp[i-1][j];
        }
    }

    printf("Maximum profit = %d", dp[n][capacity]);

    return 0;
}