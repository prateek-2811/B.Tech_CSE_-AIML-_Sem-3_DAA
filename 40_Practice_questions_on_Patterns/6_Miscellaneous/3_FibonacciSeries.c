#include <stdio.h>

int main() 
{

    int n, i;
    int a = 0, b = 1, c;

    printf("Enter number of terms: ");
    scanf("%d", &n);

    for (i = 1; i <= n; i++) {

        printf("%d ", a);

        c = a + b;
        a = b;
        b = c;
    }
printf("\n");
    return 0;
}




/*
#include <stdio.h>

int main() {

    int n, i;
    long long a = 0, b = 1, c;

    printf("Enter number of terms: ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("Enter a positive number.");
        return 0;
    }

    for (i = 1; i <= n; i++) {

        printf("%lld ", a);

        c = a + b;
        a = b;
        b = c;
    }

    return 0;
}
*/