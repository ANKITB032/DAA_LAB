#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX 1000

int comparisons = 0, worstCase = 1;

void swap(int *a, int *b) {
    int t = *a; *a = *b; *b = t;
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        comparisons++;
        if (arr[j] <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);

    int leftSize = (i + 1) - low;
    int rightSize = high - (i + 1);
    if (abs(leftSize - rightSize) <= (high - low) / 4) worstCase = 0;

    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int readData(const char *filename, int arr[]) {
    FILE *fp = fopen(filename, "r");
    int n = 0;
    while (fscanf(fp, "%d", &arr[n]) == 1) n++;
    fclose(fp);
    return n;
}

void writeData(const char *filename, int arr[], int n) {
    FILE *fp = fopen(filename, "w");
    for (int i = 0; i < n; i++) fprintf(fp, "%d ", arr[i]);
    fclose(fp);
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int choice, n, arr[MAX];
    char *inFile, *outFile;

    printf("\nMAIN MENU (QUICK SORT)\n");
    printf("1. Ascending Data\n2. Descending Data\n3. Random Data\n");
    scanf("%d", &choice);

    if (choice == 1) { inFile = "inAsce.dat"; outFile = "outQuickAsce.dat"; }
    else if (choice == 2) { inFile = "inDesc.dat"; outFile = "outQuickDesc.dat"; }
    else if (choice == 3) { inFile = "inRand.dat"; outFile = "outQuickRand.dat"; }
    else return 0;

    n = readData(inFile, arr);

    printf("\nBefore Sorting:\n");
    printArray(arr, n);

    clock_t start = clock();
    quickSort(arr, 0, n - 1);
    clock_t end = clock();

    printf("\nAfter Sorting:\n");
    printArray(arr, n);
    writeData(outFile, arr, n);

    printf("Comparisons: %d\n", comparisons);
    printf("Execution Time: %.0f ns\n", (double)(end - start) * 1e9 / CLOCKS_PER_SEC);
    printf("Scenario: %s-case\n", worstCase ? "Worst" : "Best");

    return 0;
}
