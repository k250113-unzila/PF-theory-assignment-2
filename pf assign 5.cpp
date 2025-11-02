
#include <stdio.h>
#include <string.h>

// Function prototypes
void encodeMessage(char message[]);
void decodeMessage(char message[]);
void reverseString(char str[]);
char toggleBits(char ch);

int main() {
    char message[200];
    int choice;

    while (1) {
        printf("\n=== TCS Secure Communication Utility ===\n");
        printf("1. Encode a Message\n");
        printf("2. Decode a Message\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // To consume the newline character after scanf

        switch (choice) {
            case 1:
                printf("\nEnter plain text message: ");
                fgets(message, sizeof(message), stdin);
                message[strcspn(message, "\n")] = '\0';  // Remove newline
                encodeMessage(message);
                break;

            case 2:
                printf("\nEnter encoded message: ");
                fgets(message, sizeof(message), stdin);
                message[strcspn(message, "\n")] = '\0';
                decodeMessage(message);
                break;

            case 3:
                printf("Exiting program...\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}

// Function to reverse a string
void reverseString(char str[]) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to toggle 2nd and 5th bits of a character
char toggleBits(char ch) {
    // Bits are counted from 0 (rightmost)
    ch = ch ^ (1 << 1);  // Toggle 2nd bit
    ch = ch ^ (1 << 4);  // Toggle 5th bit
    return ch;
}

// Function to encode the message
void encodeMessage(char message[]) {
    reverseString(message);  // Step 1: Reverse the message

    for (int i = 0; message[i] != '\0'; i++) {
        message[i] = toggleBits(message[i]);  // Step 2: Toggle bits
    }

    printf("\nEncoded Message:\n%s\n", message);
}

// Function to decode the message
void decodeMessage(char message[]) {
    // Decoding is just the reverse of encoding:
    // Step 1: Toggle bits again (same operation)
    for (int i = 0; message[i] != '\0'; i++) {
        message[i] = toggleBits(message[i]);
    }

    // Step 2: Reverse the string again
    reverseString(message);

    printf("\nDecoded Message:\n%s\n", message);
}

