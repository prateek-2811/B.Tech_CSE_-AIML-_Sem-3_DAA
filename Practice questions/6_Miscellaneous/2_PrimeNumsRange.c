#include <stdio.h>

int main() {

    int n, num, i, flag;

    printf("Enter limit: ");
    scanf("%d", &n);

    for (num = 2; num <= n; num++) {

        flag = 0;

        for (i = 2; i < num; i++) {

            if (num % i == 0) {
                flag = 1;
                break;
            }
        }

        if (flag == 0)
            printf("%d ", num);
    }

    return 0;
}




/*
#include <stdio.h>

int main() {

    long long n, num, i;
    int flag;

    printf("Enter the limit: ");
    scanf("%lld", &n);

    if (n < 2) {
        printf("There are no prime numbers in this range.");
        return 0;
    }

    for (num = 2; num <= n; num++) {

        flag = 0;

        for (i = 2; i <= num / i; i++) {

            if (num % i == 0) {
                flag = 1;
                break;
            }
        }

        if (flag == 0)
            printf("%lld ", num);
    }

    return 0;
}
*/