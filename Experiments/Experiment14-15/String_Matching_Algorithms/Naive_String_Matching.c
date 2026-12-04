#include <stdio.h>
#include <string.h>

int main() {
    char text[100], pat[50];
    int i, j, n, m;

    printf("Enter text: ");
    scanf("%s", text);

    printf("Enter pattern: ");
    scanf("%s", pat);

    n = strlen(text);
    m = strlen(pat);

    for(i = 0; i <= n-m; i++) {
        for(j = 0; j < m && text[i+j] == pat[j]; j++);

        if(j == m)
            printf("Pattern found at index %d\n", i);
    }

    return 0;
}