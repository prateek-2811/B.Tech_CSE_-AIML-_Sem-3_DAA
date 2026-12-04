/*
 * Project: Minimum Coin Change Optimizer

 * Demonstrates:
 * 1. Greedy algorithm
 * 2. Dynamic Programming
 * 3. Comparison of both approaches
 * 4. DP table

 * Problem model: Unlimited coin change. Each denomination may be used
 * as many times as needed. Amounts and denominations are whole-number units.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_DENOMINATIONS 50
#define MAX_AMOUNT 5000
#define MAX_LINE 256
#define INF (MAX_AMOUNT + 1)

typedef struct {
    int count;
    int coins[MAX_DENOMINATIONS];
} CoinSet;

/* Read an integer safely. Returns 1 on success and 0 on invalid input/EOF. */
int read_int(const char *prompt, int *value) {
    char line[MAX_LINE];
    char *end;
    long parsed;

    printf("%s", prompt);
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 0;
    }

    errno = 0;
    parsed = strtol(line, &end, 10);

    while (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r') {
        end++;
    }

    if (errno != 0 || end == line || *end != '\0' ||
        parsed < 0 || parsed > 2147483647L) {
        printf("Invalid input. Please enter a whole number.\n");
        return 0;
    }

    *value = (int)parsed;
    return 1;
}

/* Sort denominations in descending order for the Greedy algorithm. */
void sort_descending(int coins[], int count) {
    int i, j, temp;

    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            if (coins[j] > coins[i]) {
                temp = coins[i];
                coins[i] = coins[j];
                coins[j] = temp;
            }
        }
    }
}

/* Collect and validate denominations and target amount. */
int get_problem(CoinSet *set, int *amount) {
    int i, j, value;

    if (!read_int("How many denominations? (1-50): ", &set->count)) {
        return 0;
    }

    if (set->count < 1 || set->count > MAX_DENOMINATIONS) {
        printf("Please enter between 1 and %d denominations.\n",
               MAX_DENOMINATIONS);
        return 0;
    }

    for (i = 0; i < set->count; i++) {
        char prompt[80];
        snprintf(prompt, sizeof(prompt),
                 "Enter denomination %d (positive integer): ", i + 1);

        if (!read_int(prompt, &value)) {
            return 0;
        }
        if (value <= 0) {
            printf("Denominations must be greater than zero.\n");
            return 0;
        }

        for (j = 0; j < i; j++) {
            if (set->coins[j] == value) {
                printf("Duplicate denominations are not allowed.\n");
                return 0;
            }
        }
        set->coins[i] = value;
    }

    if (!read_int("Enter target amount (0-5000): ", amount)) {
        return 0;
    }
    if (*amount > MAX_AMOUNT) {
        printf("For this demonstration, the target amount cannot exceed %d.\n",
               MAX_AMOUNT);
        return 0;
    }

    sort_descending(set->coins, set->count);
    return 1;
}

/* Greedy: repeatedly take the largest denomination that fits. */
int greedy_change(const CoinSet *set, int amount, int used[]) {
    int i, remaining = amount, total = 0;

    for (i = 0; i < set->count; i++) {
        used[i] = remaining / set->coins[i];
        total += used[i];
        remaining %= set->coins[i];
    }

    if (remaining != 0) {
        return -1; /* Exact change cannot be made using these denominations. */
    }
    return total;
}

/*
 * Dynamic Programming:
 * dp[a] = minimum number of coins needed to make amount a.
 * choice[a] stores the last denomination used to reach the optimal answer.
 */
int dynamic_change(const CoinSet *set, int amount, int dp[], int choice[]) {
    int a, i;

    for (a = 0; a <= amount; a++) {
        dp[a] = INF;
        choice[a] = -1;
    }
    dp[0] = 0;

    for (a = 1; a <= amount; a++) {
        for (i = 0; i < set->count; i++) {
            int coin = set->coins[i];

            if (coin <= a && dp[a - coin] != INF &&
                dp[a - coin] + 1 < dp[a]) {
                dp[a] = dp[a - coin] + 1;
                choice[a] = coin;
            }
        }
    }

    return dp[amount] == INF ? -1 : dp[amount];
}

void print_greedy_result(const CoinSet *set, int amount) {
    int used[MAX_DENOMINATIONS] = {0};
    int total, i;

    printf("\n--- GREEDY ALGORITHM ---\n");
    total = greedy_change(set, amount, used);

    if (total < 0) {
        printf("Exact change cannot be made with these denominations.\n");
        return;
    }

    printf("Target amount: %d\n", amount);
    printf("Selected coins:\n");
    for (i = 0; i < set->count; i++) {
        if (used[i] > 0) {
            printf("  %d x %d = %d\n", set->coins[i], used[i],
                   set->coins[i] * used[i]);
        }
    }
    printf("Total coins used: %d\n", total);
    printf("Time complexity: O(n log n) for sorting + O(n) selection.\n");
    printf("Note: Greedy is not guaranteed to be optimal for every coin set.\n");
}

void print_dp_result(const CoinSet *set, int amount) {
    int dp[MAX_AMOUNT + 1];
    int choice[MAX_AMOUNT + 1];
    int total, remaining, i;
    int counts[MAX_DENOMINATIONS] = {0};

    printf("\n--- DYNAMIC PROGRAMMING ---\n");
    total = dynamic_change(set, amount, dp, choice);

    if (total < 0) {
        printf("Exact change cannot be made with these denominations.\n");
        return;
    }

    remaining = amount;
    while (remaining > 0) {
        int coin = choice[remaining];
        if (coin <= 0) {
            printf("Could not reconstruct the solution.\n");
            return;
        }
        for (i = 0; i < set->count; i++) {
            if (set->coins[i] == coin) {
                counts[i]++;
                break;
            }
        }
        remaining -= coin;
    }

    printf("Target amount: %d\n", amount);
    printf("Optimal coin combination:\n");
    for (i = 0; i < set->count; i++) {
        if (counts[i] > 0) {
            printf("  %d x %d = %d\n", set->coins[i], counts[i],
                   set->coins[i] * counts[i]);
        }
    }
    printf("Minimum coins required: %d\n", total);
    printf("Time complexity: O(n x amount)\n");
    printf("Space complexity: O(amount)\n");
}

void compare_algorithms(const CoinSet *set, int amount) {
    int used[MAX_DENOMINATIONS] = {0};
    int dp[MAX_AMOUNT + 1];
    int choice[MAX_AMOUNT + 1];
    int greedy_total, dp_total;

    greedy_total = greedy_change(set, amount, used);
    dp_total = dynamic_change(set, amount, dp, choice);

    printf("\n--- ALGORITHM COMPARISON ---\n");
    printf("Target amount: %d\n", amount);

    if (greedy_total < 0) {
        printf("Greedy: No exact solution found.\n");
    } else {
        printf("Greedy: %d coin(s)\n", greedy_total);
    }

    if (dp_total < 0) {
        printf("Dynamic Programming: No exact solution exists.\n");
    } else {
        printf("Dynamic Programming: %d coin(s)\n", dp_total);
    }

    if (dp_total < 0) {
        printf("Result: The amount cannot be formed using these denominations.\n");
    } else if (greedy_total < 0) {
        printf("Result: Dynamic Programming found a solution that Greedy missed.\n");
    } else if (greedy_total == dp_total) {
        printf("Result: Both approaches use the same number of coins.\n");
    } else {
        printf("Result: Greedy used %d extra coin(s). DP found the optimal solution.\n",
               greedy_total - dp_total);
    }
}

void display_dp_table(const CoinSet *set, int amount) {
    int dp[MAX_AMOUNT + 1];
    int choice[MAX_AMOUNT + 1];
    int a, result;

    result = dynamic_change(set, amount, dp, choice);

    printf("\n--- DYNAMIC PROGRAMMING TABLE ---\n");
    printf("Amount : Minimum coins\n");
    printf("-----------------------\n");
    for (a = 0; a <= amount; a++) {
        if (dp[a] == INF) {
            printf("%6d : Not possible\n", a);
        } else {
            printf("%6d : %d\n", a, dp[a]);
        }
    }

    if (result < 0) {
        printf("\nThe target amount cannot be formed exactly.\n");
    } else {
        printf("\nMinimum coins for amount %d: %d\n", amount, result);
    }
}

void about_project(void) {
    printf("\n--- ABOUT THE PROJECT ---\n");
    printf("Minimum Coin Change Optimizer\n\n");
    printf("This project compares two algorithmic approaches:\n");
    printf("1. Greedy: chooses the largest coin that fits at each step.\n");
    printf("2. Dynamic Programming: builds optimal answers for smaller amounts.\n\n");
    printf("Social use case:\n");
    printf("A community welfare centre can use a change calculator when\n");
    printf("charging subsidised prices for essential goods. Correct change\n");
    printf("helps make small transactions clearer and more consistent.\n\n");
    printf("This is a demonstration program, not a payment or accounting system.\n");
}

void print_menu(void) {
    printf("\n====================================================\n");
    printf("          MINIMUM COIN CHANGE OPTIMIZER\n");
    printf("====================================================\n");
    printf("  1. Calculate change using Greedy\n");
    printf("  2. Calculate minimum coins using Dynamic Programming\n");
    printf("  3. Compare Greedy and Dynamic Programming\n");
    printf("  4. Display Dynamic Programming table\n");
    printf("  5. About the project\n");
    printf("  6. Exit\n");
    printf("====================================================\n");
}

int main(void) {
    int menu_choice;
    CoinSet set;
    int amount;

    printf("Welcome to the Minimum Coin Change Optimizer!\n");
    printf("Example: denominations 1, 3, 4 and target amount 6.\n");

    while (1) {
        print_menu();

        if (!read_int("Enter your choice: ", &menu_choice)) {
            printf("Input error. Exiting program.\n");
            return 1;
        }

        if (menu_choice == 6) {
            printf("Thank you for using the optimizer. Goodbye!\n");
            break;
        }

        if (menu_choice == 5) {
            about_project();
            continue;
        }

        if (menu_choice < 1 || menu_choice > 6) {
            printf("Invalid menu choice. Select a number from 1 to 6.\n");
            continue;
        }

        printf("\nEnter the denominations and target amount.\n");
        printf("Tip: Try denominations 1, 3, 4 and target amount 6.\n");

        if (!get_problem(&set, &amount)) {
            printf("Could not read the problem. Returning to the menu.\n");
            continue;
        }

        switch (menu_choice) {
            case 1:
                print_greedy_result(&set, amount);
                break;
            case 2:
                print_dp_result(&set, amount);
                break;
            case 3:
                compare_algorithms(&set, amount);
                break;
            case 4:
                display_dp_table(&set, amount);
                break;
            default:
                break;
        }
    }

    return 0;
}
