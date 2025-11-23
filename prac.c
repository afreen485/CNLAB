#include <stdio.h>
#include <string.h>

void xor(char *a, char *b, int n) {
    for(int i = 1; i < n; i++) {
        a[i] = (a[i] == b[i]) ? '0' : '1';
    }
}

void crc(char *data, char *gen) {
    int n = strlen(gen);
    char temp[50];
    strcpy(temp, data);

    int len = strlen(data);
    for(int i = 0; i <= len - n; ) {
        if(temp[i] == '1') {
            xor(&temp[i], gen, n);
        }
        i++;
        while(temp[i] != '1' && i < len - n + 1) i++;
    }

    printf("Remainder (CRC): ");
    for(int i = len - n + 1; i < len; i++)
        printf("%c", temp[i]);
    printf("\n");
}

int main() {
    char data[50], gen[50];
    int n;

    printf("Enter data bits: ");
    scanf("%s", data);

    printf("Enter generator bits: ");
    scanf("%s", gen);

    n = strlen(gen);
    strcat(data, "000"); // append n-1 zeros
    crc(data, gen);

    return 0;
}
