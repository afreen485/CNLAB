#include <stdio.h>
#include <string.h>

void xor_div(char data[], char poly[])
{
    int i, j;
    int datalen = strlen(data);
    int polylen = strlen(poly);

    for (i = 0; i <= datalen - polylen; i++)
    {
        if (data[i] == '1')           // compare, not assign
        {
            for (j = 0; j < polylen; j++)
            {
                // XOR between characters '0'/'1'
                data[i + j] = (data[i + j] == poly[j]) ? '0' : '1';
            }
        }
        // if data[i] == '0', skip (no change)
    }
}

int main()
{
    char data[64], poly[64];
    char temp[128];
    char rem[64], rem1[64];
    int i;
    int error = 0;

    printf("Enter the data (binary string): ");
    if (scanf("%63s", data) != 1) return 1;

    printf("Enter the generator polynomial (binary string): ");
    if (scanf("%63s", poly) != 1) return 1;

    int datalen = strlen(data);
    int polylen = strlen(poly);

    // prepare temp = data appended with (polylen-1) zeros
    strcpy(temp, data);
    int tlen = strlen(temp);
    for (i = 0; i < polylen - 1; i++)
        temp[tlen + i] = '0';
    temp[tlen + polylen - 1] = '\0';

    printf("Appended data : %s\n", temp);

    // perform division on temp to get remainder
    xor_div(temp, poly);

    // remainder is last (polylen-1) characters of temp (starting at index datalen)
    for (i = datalen; i < datalen + polylen - 1; i++)
        rem[i - datalen] = temp[i];
    rem[polylen - 1] = '\0';

    printf("Remainder : %s\n", rem);

    // Append remainder to original data to form transmitted frame
    char tx[128];
    strcpy(tx, data);
    strcat(tx, rem);
    printf("Transmitted data (data+remainder) : %s\n", tx);

    // Now check at receiver side: perform division again on tx
    strcpy(temp, tx);
    xor_div(temp, poly);

    // get remainder after division of received data
    for (i = datalen; i < datalen + polylen - 1; i++)
        rem1[i - datalen] = temp[i];
    rem1[polylen - 1] = '\0';

    printf("Remainder at receiver : %s\n", rem1);

    // check if any bit in remainder is '1' -> error
    error = 0;
    for (i = 0; i < polylen - 1; i++)
    {
        if (rem1[i] != '0')
        {
            error = 1;
            break;
        }
    }

    if (error)
        printf("Data corrupted during transmission\n");
    else
        printf("Data received with no errors\n");

    return 0;
}