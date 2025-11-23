#include <stdio.h>

int main() {
    int total, win, base = 0;
    char ack;

    printf("Enter total frames: ");
    scanf("%d", &total);
    printf("Enter window size: ");
    scanf("%d", &win);

    while (base < total) {
        int end = base + win;
        if (end > total) end = total;

        printf("\nSender window: %d to %d\n", base, end - 1);

        for (int i = base; i < end; i++)
            printf("Sending frame %d\n", i);

        int lost = -1;
        for (int i = base; i < end; i++) {
            printf("Frame %d received? (Y/N): ", i);
            scanf(" %c", &ack);
            if (ack == 'n' || ack == 'N') {
                lost = i;
                printf("Frame %d lost!\n", i);
                break;
            } else
                printf("ACK %d sent\n", i);
        }

        if (lost == -1)
            base = end;       // all acknowledged
        else
            base = lost;      // resend from lost frame
    }

    printf("\nAll frames sent and acknowledged!\n");
    return 0;
}
