
#include <stdio.h>

int main() {
    int n, W, i, w;

    printf("Enter number of items: ");
    scanf("%d", &n);

    int wt[n + 1], val[n + 1];

    printf("\nEnter weight and value for each item:\n");

    for (i = 1; i <= n; i++) {
        printf("Item %d - Enter weight: ", i);
        scanf("%d", &wt[i]);

        printf("Item %d - Enter value: ", i);
        scanf("%d", &val[i]);
    }

    printf("\nEnter knapsack capacity: ");
    scanf("%d", &W);

    int dp[n + 1][W + 1];

    for (i = 0; i <= n; i++) {
        for (w = 0; w <= W; w++) {
            if (i == 0 || w == 0) {
                dp[i][w] = 0;
            }
            else if (wt[i] <= w) {
                int include = val[i] + dp[i - 1][w - wt[i]];
                int exclude = dp[i - 1][w];

                dp[i][w] = (include > exclude) ? include : exclude;
            }
            else {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    printf("\nMaximum value: %d\n", dp[n][W]);

    printf("Selected items: ");
    w = W;

    for (i = n; i > 0; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            printf("%d ", i);
            w -= wt[i];
        }
    }

    printf("\n");

    return 0;
}
