#include <stdio.h>
#include <string.h>

void encryptRailFence(char *text, int rails) {
    int len = strlen(text);
    char fence[rails][len];
    
    for(int i = 0; i < rails; i++)
        for(int j = 0; j < len; j++)
            fence[i][j] = '.'; // Use dot for empty space visual

    int row = 0, dir = 0;
    for(int i = 0; i < len; i++) {
        fence[row][i] = text[i];
        if(row == 0 || row == rails - 1) dir = !dir;
        row += (dir) ? 1 : -1;
    }

    printf("\n--- Visual Rail Pattern ---\n");
    for(int i = 0; i < rails; i++) {
        for(int j = 0; j < len; j++) {
            printf("%c  ", fence[i][j]);
        }
        printf("\n");
    }

    printf("\nCipher Text: ");
    for(int i = 0; i < rails; i++)
        for(int j = 0; j < len; j++)
            if(fence[i][j] != '.') printf("%c", fence[i][j]);
    printf("\n");
}

int main() {
    char text[100]; int r;
    printf("Enter Plain Text: "); scanf("%s", text);
    printf("Enter Number of Rails: "); scanf("%d", &r);
    encryptRailFence(text, r);
    return 0;
}