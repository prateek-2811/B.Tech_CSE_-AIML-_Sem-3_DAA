#include <stdio.h>
#include <string.h>

int main() {
    char text[100], pat[50];
    int lps[50], i, j, len, n, m;

    printf("Enter text: ");
    scanf("%s", text);

    printf("Enter pattern: ");
    scanf("%s", pat);

    n = strlen(text);
    m = strlen(pat);

    lps[0] = 0;
    len = 0;
    i = 1;

    while(i < m) {
        if(pat[i] == pat[len]) {
            lps[i++] = ++len;
        }
        else if(len != 0) {
            len = lps[len-1];
        }
        else {
            lps[i++] = 0;
        }
    }

    i = 0;
    j = 0;

    while(i < n) {
        if(text[i] == pat[j]) {
            i++;
            j++;
        }

        if(j == m) {
            printf("Pattern found at index %d\n", i-j);
            j = lps[j-1];
        }
        else if(i < n && text[i] != pat[j]) {
            if(j != 0)
                j = lps[j-1];
            else
                i++;
        }
    }

    return 0;
}