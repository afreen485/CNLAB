#include <stdio.h>
#include <string.h>

int main() {
    char text[100];
    int key, i;

    printf("Enter text: ");
    gets(text);  // read input
    printf("Enter key (number): ");
    scanf("%d", &key);

    // Encryption
    for(i = 0; text[i] != '\0'; i++){
        text[i] = text[i] + key;
    }
    printf("Encrypted text: %s\n", text);

    // Decryption
    for(i = 0; text[i] != '\0'; i++){
        text[i] = text[i] - key;
    }
    printf("Decrypted text: %s\n", text);

    return 0;
}