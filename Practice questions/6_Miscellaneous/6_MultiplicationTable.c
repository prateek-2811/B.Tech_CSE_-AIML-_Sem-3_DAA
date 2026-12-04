#include <stdio.h>

int main() {

    int n, i;

    printf("Enter a number: ");
    scanf("%d", &n);

    for (i = 1; i <= 10; i++) {
        printf("%d x %d = %d\n", n, i, n * i);
    }

    return 0;
}




/*
#include <stdio.h>

int main() {

    long long n, i;

    printf("Enter a number: ");
    scanf("%lld", &n);

    for (i = 1; i <= 10; i++) {

        printf("%lld x %lld = %lld\n", n, i, n * i);
    }

    return 0;
}
*/
