#include <stdio.h>
#include <string.h>

void reverseString(char str[]) {
    int i, j;
    char temp;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

void toggleBits(char *c) {
    *c ^= (1 << 1);
    *c ^= (1 << 4);
}

void encodeMessage(char message[]) {
    reverseString(message);
    for (int i = 0; message[i] != '\0'; i++)
        toggleBits(&message[i]);
    printf("Encoded Message: %s\n", message);
}

void decodeMessage(char message[]) {
    for (int i = 0; message[i] != '\0'; i++)
        toggleBits(&message[i]);
    reverseString(message);
    printf("Decoded Message: %s\n", message);
}

int main() {
    char message[500];
    int choice;
    do {
        printf("\n==============================\n");
        printf(" TCS Secure Message System\n");
        printf("==============================\n");
        printf("1. Encode Message\n");
        printf("2. Decode Message\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                printf("Enter message to encode: ");
                fgets(message, sizeof(message), stdin);
                message[strcspn(message, "\n")] = '\0';
                encodeMessage(message);
                break;
            case 2:
                printf("Enter message to decode: ");
                fgets(message, sizeof(message), stdin);
                message[strcspn(message, "\n")] = '\0';
                decodeMessage(message);
                break;
            case 3:
                printf("Exiting system.\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 3);

    return 0;
}


