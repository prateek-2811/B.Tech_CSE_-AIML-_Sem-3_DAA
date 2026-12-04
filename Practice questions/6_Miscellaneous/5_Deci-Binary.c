#include <stdio.h>

int main() {

    int n, remainder, binary = 0, place = 1;

    printf("Enter a decimal number: ");
    scanf("%d", &n);

    while (n != 0) {

        remainder = n % 2;

        binary = binary + remainder * place;

        place = place * 10;

        n = n / 2;
    }

    printf("Binary = %d \n", binary);

    return 0;
}




/*
#include <stdio.h>

int main() {

    unsigned long long n;
    int binary[64];
    int i = 0, j;

    printf("Enter a decimal number: ");
    scanf("%llu", &n);

    if (n == 0) {
        printf("Binary = 0");
        return 0;
    }

    while (n > 0) {

        binary[i] = n % 2;
        n = n / 2;
        i++;
    }

    printf("Binary = ");

    for (j = i - 1; j >= 0; j--) {
        printf("%d", binary[j]);
    }

    return 0;
}
*/