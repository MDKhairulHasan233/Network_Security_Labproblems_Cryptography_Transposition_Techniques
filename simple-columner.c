#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

void encryptColumnar(char *text, int cols, int *order) {
    int tLen = strlen(text);
    int rows = (tLen / cols) + (tLen % cols != 0);
    char matrix[rows][cols];
    int k = 0;

    // Fill Matrix
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            if(k < tLen) matrix[i][j] = text[k++];
            else matrix[i][j] = 'X'; // Padding
        }
    }

    printf("\n--- Transposition Matrix ---\n");
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) printf("%c\t", matrix[i][j]);
        printf("\n");
    }

    printf("\nCipher Text (based on order): ");
    for(int i = 0; i < cols; i++) {
        int colIdx = order[i] - 1; // Convert 1-based to 0-based index
        for(int j = 0; j < rows; j++) {
            printf("%c", matrix[j][colIdx]);
        }
    }
    printf("\n");
}

int main() {
    char text[100];
    int cols, choice;

    printf("Enter Plain Text: ");
    scanf("%s", text);
    printf("Enter Number of Columns: ");
    scanf("%d", &cols);

    int *order = (int *)malloc(cols * sizeof(int));

    printf("\nChoose Shuffle Mode:\n1. Random\n2. Enter Manual Order\nChoice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        srand(time(NULL));
        for (int i = 0; i < cols; i++) order[i] = i + 1;
        for (int i = cols - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            int temp = order[i];
            order[i] = order[j];
            order[j] = temp;
        }
    } else {
        int valid = 0;
        while (!valid) {
            valid = 1;
            int count[100] = {0}; // Track duplicates
            printf("Enter the shuffle order (e.g., if 3 cols, enter '3 1 2'): ");
            for (int i = 0; i < cols; i++) {
                scanf("%d", &order[i]);
                if (order[i] < 1 || order[i] > cols) {
                    valid = 0;
                }
                count[order[i]]++;
                if (count[order[i]] > 1) {
                    valid = 0;
                }
            }
            if (!valid) {
                printf("Error: Invalid order! Ensure numbers are 1-%d and unique.\n", cols);
            }
        }
    }

    printf("Using Order: ");
    for(int i = 0; i < cols; i++) printf("%d ", order[i]);
    
    encryptColumnar(text, cols, order);

    free(order);
    return 0;
}