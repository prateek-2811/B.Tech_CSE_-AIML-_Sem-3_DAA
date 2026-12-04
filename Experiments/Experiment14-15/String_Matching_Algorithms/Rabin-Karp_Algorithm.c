#include <stdio.h>
#include <string.h>

int main() {
    char text[100], pat[50];
    int i, j, n, m, th = 0, ph = 0;

    printf("Enter text: ");
    scanf("%s", text);

    printf("Enter pattern: ");
    scanf("%s", pat);

    n = strlen(text);
    m = strlen(pat);

    for(i = 0; i < m; i++) {
        th += text[i];
        ph += pat[i];
    }

    for(i = 0; i <= n-m; i++) {
        if(th == ph) {
            for(j = 0; j < m && text[i+j] == pat[j]; j++);

            if(j == m)
                printf("Pattern found at index %d\n", i);
        }

        if(i < n-m)
            th = th - text[i] + text[i+m];
    }

    return 0;
}