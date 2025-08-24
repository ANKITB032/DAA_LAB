#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int main() {
    FILE *fp;
    int n, i;
    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n];
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        fscanf(fp, "%d", &arr[i]);
    }
    fclose(fp);

    int smallest = INT_MAX, second_smallest = INT_MAX;
    int largest = INT_MIN, second_largest = INT_MIN;

    for (i = 0; i < n; i++) {
        int val = arr[i];

        if (val < smallest) {
            second_smallest = smallest;
            smallest = val;
        } else if (val < second_smallest && val != smallest) {
            second_smallest = val;
        }

        if (val > largest) {
            second_largest = largest;
            largest = val;
        } else if (val > second_largest && val != largest) {
            second_largest = val;
        }
    }

    printf("Second smallest: %d\n", second_smallest);
    printf("Second largest: %d\n", second_largest);
    return 0;
}
