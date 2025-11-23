#include <stdio.h>

int main() {
    int bucketSize, leakRate, time, i, packet;

    printf("Enter bucket size: ");
    scanf("%d", &bucketSize);
    printf("Enter leak rate per second: ");
    scanf("%d", &leakRate);
    printf("Enter number of seconds: ");
    scanf("%d", &time);

    int current = 0;
    for(i = 1; i <= time; i++){
        printf("Enter packets arriving at second %d: ", i);
        scanf("%d", &packet);
        current += packet;

        if(current > bucketSize){
            printf("Overflow! %d packets dropped.\n", current - bucketSize);
            current = bucketSize;
        }

        printf("Packets in bucket before leaking: %d\n", current);
        current -= leakRate;
        if(current < 0) current = 0;
        printf("Packets in bucket after leaking: %d\n\n", current);
    }

    return 0;
}