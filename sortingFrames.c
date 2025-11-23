#include <stdio.h>

int main() {
    int n, i, j, temp;

    printf("Enter number of frames in buffer: ");
    scanf("%d", &n);

    int frames[n];
    printf("Enter frame numbers: ");
    for(i = 0; i < n; i++)
        scanf("%d", &frames[i]);

    // Sorting frames (ascending order)
    for(i = 0; i < n-1; i++) {
        for(j = i+1; j < n; j++) {
            if(frames[i] > frames[j]) {
                temp = frames[i];
                frames[i] = frames[j];
                frames[j] = temp;
            }
        }
    }

    printf("Frames after sorting:\n");
    for(i = 0; i < n; i++)
        printf("%d ", frames[i]);

    return 0;
}