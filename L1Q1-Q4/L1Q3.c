#include <stdio.h>
int main() {
    FILE *fp;
    int n, i, j;
    printf("Enter how many numbers you want to read from file: ");
    scanf("%d", &n);
    int arr[n], count[n];
    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("File not found!\n");
        return 1;
    }
    for (i = 0; i < n; i++) {
        fscanf(fp, "%d", &arr[i]);
        count[i] = -1;
    }
    fclose(fp);
    int total_duplicates = 0, max_count = 0, most_repeating = arr[0];
    for (i = 0; i < n; i++) {
        int c = 1;
        for (j = i+1; j < n; j++) {
            if (arr[i] == arr[j]) {
                c++;
                count[j] = 0;  // mark as counted
            }
        }
        if (count[i] != 0) {
            count[i] = c;
            if (c > 1) total_duplicates++;
            if (c > max_count) {
                max_count = c;
                most_repeating = arr[i];
            }
        }
    }
    printf("Array elements: ");
    for (i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\nTotal number of duplicate values = %d\n", total_duplicates);
    printf("Most repeating element = %d\n", most_repeating);
    return 0;
}
