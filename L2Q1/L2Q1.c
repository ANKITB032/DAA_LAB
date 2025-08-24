#include <stdio.h>
#include <stdlib.h>

// Recursive function to print binary (16-bit) directly using printf
void printBinaryToFile(FILE *fp, int num, int bitsLeft) {
    if (bitsLeft == 0) return;
    printBinaryToFile(fp, num / 2, bitsLeft - 1);
    fprintf(fp, "%d", num % 2);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <n> <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);
    char *inputFile = argv[2];
    char *outputFile = argv[3];

    FILE *inFile = fopen(inputFile, "r");
    if (inFile == NULL) {
        printf("Error: Cannot open input file.\n");
        return 1;
    }

    FILE *outFile = fopen(outputFile, "w");
    if (outFile == NULL) {
        printf("Error: Cannot open output file.\n");
        fclose(inFile);
        return 1;
    }

    int number, count = 0;
    while (count < n && fscanf(inFile, "%d", &number) == 1) {
        fprintf(outFile, "The binary equivalent of %d is ", number);
        printBinaryToFile(outFile, number, 16);  // 16-bit binary
        fprintf(outFile, "\n");
        count++;
    }

    fclose(inFile);
    fclose(outFile);

    // Display output on terminal using printf
    FILE *showFile = fopen(outputFile, "r");
    if (showFile == NULL) {
        printf("Error: Cannot open output file for reading.\n");
        return 1;
    }

    char line[100];
    while (fgets(line, sizeof(line), showFile)) {
        printf("%s", line);
    }

    fclose(showFile);
    return 0;
}
