#include<stdio.h>

struct RoutingTable {
    unsigned distance[20];  // Distance to each destination node
    unsigned nextHop[20];   //immediate node ,allows only non-negative integers
} rt[10];

int main() {
    int costMatrix[20][20];  
    int numNodes;            
    int i, j, k;             
    int updated;             // Flag to check if any update is made in the routing table

    printf("\nEnter the number of nodes (routers): ");
    scanf("%d", &numNodes);

    printf("\nEnter the cost matrix:\n");
    for (i = 0; i < numNodes; i++) {
        for (j = 0; j < numNodes; j++) {
            scanf("%d", &costMatrix[i][j]);

            if (i == j) {
                costMatrix[i][j] = 0;
            }

            rt[i].distance[j] = costMatrix[i][j]; // Initial distance
            rt[i].nextHop[j] = j;           // Initial next hop (direct connection)
        }
    }

    // Apply Distance Vector Routing algorithm (Bellman-Ford logic)
    do {
        updated = 0;  // Assume no updates

        for (i = 0; i < numNodes; i++) {
            for (j = 0; j < numNodes; j++) {
                for (k = 0; k < numNodes; k++) {
                    // Check if the path from i to j via k is shorter
                    if (rt[i].distance[j] > costMatrix[i][k] + rt[k].distance[j]) {
                        rt[i].distance[j] = costMatrix[i][k] + rt[k].distance[j];
                        rt[i].nextHop[j] = k; // Update next hop
                        updated = 1;          // Mark that an update occurred
                    }
                }
            }
        }
    } while (updated);  // Repeat until no updates

    // Print final routing tables
    for (i = 0; i < numNodes; i++) {
        printf("\nRouting Table for Router %d:\n", i + 1);
        printf("Destination\tNext Hop\tDistance\n");
        for (j = 0; j < numNodes; j++) {
            printf("     %d\t\t   %d\t\t   %d\n", j + 1, rt[i].nextHop[j] + 1, rt[i].distance[j]);
        }
    }

    printf("\n");
    return 0;
}