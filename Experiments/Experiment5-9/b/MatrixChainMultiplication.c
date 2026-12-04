#include <stdio.h>
#include <limits.h>

int main() {
    int n, i, j, k, L;

    printf("Enter the number of matrices: ");
    scanf("%d", &n);

    if (n < 1) {
        printf("Number of matrices must be at least 1.\n");
        return 1;
    }

    int p[n + 1];
    int dp[n + 1][n + 1];

    printf("\nEnter the dimensions of the matrices.\n");
    printf("For n matrices, enter n+1 dimensions.\n");
    printf("Example: For 3 matrices (10x30, 30x5, 5x60), enter 10 30 5 60\n");

    for (i = 0; i <= n; i++) {
        printf("Enter dimension p[%d]: ", i);
        scanf("%d", &p[i]);

        if (p[i] <= 0) {
            printf("Dimensions must be positive.\n");
            return 1;
        }
    }

    for (i = 1; i <= n; i++) {
        dp[i][i] = 0;
    }

    for (L = 2; L <= n; L++) {
        for (i = 1; i <= n - L + 1; i++) {
            j = i + L - 1;
            dp[i][j] = INT_MAX;

            for (k = i; k < j; k++) {
                int cost = dp[i][k] + dp[k + 1][j]
                         + p[i - 1] * p[k] * p[j];

                if (cost < dp[i][j]) {
                    dp[i][j] = cost;
                }
            }
        }
    }

    printf("\nMinimum number of scalar multiplications: %d\n",
           dp[1][n]);

    return 0;
}

