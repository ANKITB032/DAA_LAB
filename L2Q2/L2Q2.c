#include <stdio.h>
#include <stdlib.h>

// Recursive function to compute GCD
int gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *inFile = fopen(argv[1], "r");
    FILE *outFile = fopen(argv[2], "w");

    if (!inFile || !outFile) {
        printf("Error opening input/output file.\n");
        return 1;
    }

    int a, b;
    int count = 0;

    while (fscanf(inFile, "%d %d", &a, &b) == 2) {
        int result = gcd(a, b);
        fprintf(outFile, "The GCD of %d and %d is %d\n", a, b, result);
        count++;
    }

    fclose(inFile);
    fclose(outFile);

    // Check if we had at least 20 pairs
    if (count < 20) {
        printf("Warning: Less than 20 pairs found in input file (only %d).\n", count);
    }

    // Display output
    FILE *showFile = fopen(argv[2], "r");
    if (!showFile) {
        printf("Error opening output file for display.\n");
        return 1;
    }

    char line[100];
    while (fgets(line, sizeof(line), showFile)) {
        printf("%s", line);
    }

    fclose(showFile);
    return 0;
}
