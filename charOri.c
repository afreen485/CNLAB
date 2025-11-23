#include <stdio.h>
#include <string.h>

#define MAX 100
#define FLAG "flag"
#define ESC "esc"

void character_stuffing(char data[],char stuffed[]) {
    strcat(stuffed, FLAG);  // Start with FLAG

    char *token = strtok(data, " ");  // Split by space
    while (token != NULL) {
        if (strcmp(token, FLAG) == 0 || strcmp(token, ESC) == 0) {
            strcat(stuffed, " ");
            strcat(stuffed, ESC);   // Add ESC before reserved words
        }
        strcat(stuffed, " ");
        strcat(stuffed, token);
        token = strtok(NULL, " ");
    }
   
    strcat(stuffed, " ");
    strcat(stuffed, FLAG);  // End with FLAG
}

void character_destuffing(char stuffed[], char destuffed[]) {
    char *token = strtok(stuffed, " ");  // Split by space
    int started = 0;  // To detect between the two FLAGs

    while (token != NULL) {
        if (strcmp(token, FLAG) == 0) {
            if (!started) {
                started = 1; // First FLAG found start copying after this
            } else {
                break; // Second FLAG found stop
            }
        }
        else if (strcmp(token, ESC) == 0) {
            // Skip ESC itself, just move to the next token
            token = strtok(NULL, " ");
            if (token != NULL) {
                strcat(destuffed, token);
                strcat(destuffed, " ");
            }
            token = strtok(NULL, " ");
            continue;
        }
        else if (started) {
            strcat(destuffed, token);
            strcat(destuffed, " ");
        }

        token = strtok(NULL, " ");
    }

    // Remove trailing space if any
    int len = strlen(destuffed);
    if (len > 0 && destuffed[len - 1] == ' ')
        destuffed[len - 1] = '\0';
}

int main() {
    char data[MAX],stuffed[MAX] = "",destuffed[MAX] = "";

    printf("Enter string : ");
    fgets(data,MAX,stdin);    
    data[strcspn(data,"\n")]='\0';//quotes imp strcspn() stands for String Complement Span. finds \n first occurence

    printf("Original string : %s\n",data);
    character_stuffing(data,stuffed);
    printf("Stuffed Data: %s\n", stuffed);

    character_destuffing(stuffed,destuffed);
    printf("Destuffed Data: %s\n", destuffed);


    return 0;
}