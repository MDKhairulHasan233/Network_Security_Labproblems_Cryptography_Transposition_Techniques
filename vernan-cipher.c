#include <stdio.h>
#include <string.h>
#include <ctype.h>

void vernamProcess(char *text, char *key) {
    int len = strlen(text);
    int pt[len], k[len], sum[len];

    printf("\n1. Plain Text:   ");
    for(int i=0; i<len; i++) {
        pt[i] = toupper(text[i]) - 'A';
        printf("%c(%02d) ", toupper(text[i]), pt[i]);
    }

    printf("\n2. One-time Pad: ");
    for(int i=0; i<len; i++) {
        k[i] = toupper(key[i]) - 'A';
        printf("%c(%02d) ", toupper(key[i]), k[i]);
    }

    printf("\n3. Initial Sum:  ");
    for(int i=0; i<len; i++) {
        sum[i] = pt[i] + k[i];
        printf("%02d    ", sum[i]);
    }

    printf("\n4. Sub    26:    ");
    for(int i=0; i<len; i++) {
        if(sum[i] >= 26) sum[i] -= 26;
        else sum[i] = sum[i];
        
        printf("%02d    ", sum[i]);
    }

    printf("\n5. Cipher Text:  ");
    for(int i=0; i<len; i++) {
        printf("%c     ", sum[i] + 'A');
    }
    printf("\n");
}

int main() {
    char t[100], k[100];
    printf("Enter Plain Text: "); scanf("%s", t);
    printf("Enter Key (same length): "); scanf("%s", k);
    vernamProcess(t, k);
    return 0;
}