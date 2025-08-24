#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct person {
    int id;
    char name[50];
    int age;
    int height;
    int weight;
};

void displayPersons(struct person arr[], int n) {
    printf("\n%-5s %-20s %-5s %-7s %-7s\n", "ID", "Name", "Age", "Height", "Weight");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-5d %-7d %-7d\n",
               arr[i].id,
               arr[i].name,
               arr[i].age,
               arr[i].height,
               arr[i].weight);
    }
}

void swap(struct person *a, struct person *b) {
    struct person temp = *a;
    *a = *b;
    *b = temp;
}

void minHeapifyByAge(struct person arr[], int n, int i) {
    int smallest = i;
    int left = 2*i + 1;
    int right = 2*i + 2;

    if (left < n && arr[left].age < arr[smallest].age)
        smallest = left;
    if (right < n && arr[right].age < arr[smallest].age)
        smallest = right;

    if (smallest != i) {
        swap(&arr[i], &arr[smallest]);
        minHeapifyByAge(arr, n, smallest);
    }
}

void createMinHeapByAge(struct person arr[], int n) {
    for (int i = n/2 - 1; i >= 0; i--)
        minHeapifyByAge(arr, n, i);
}

void maxHeapifyByWeight(struct person arr[], int n, int i) {
    int largest = i;
    int left = 2*i + 1;
    int right = 2*i + 2;

    if (left < n && arr[left].weight > arr[largest].weight)
        largest = left;
    if (right < n && arr[right].weight > arr[largest].weight)
        largest = right;

    if (largest != i) {
        swap(&arr[i], &arr[largest]);
        maxHeapifyByWeight(arr, n, largest);
    }
}

void createMaxHeapByWeight(struct person arr[], int n) {
    for (int i = n/2 - 1; i >= 0; i--)
        maxHeapifyByWeight(arr, n, i);
}

void readDataFromFile(char *filename, struct person **arr, int *n) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Error: Cannot open file %s\n", filename);
        return;
    }
    fscanf(fp, "%d", n);

    *arr = malloc((*n) * sizeof(struct person));
    for (int i = 0; i < *n; i++) {
        fscanf(fp, "%d %s %d %d %d",
               &((*arr)[i].id),
               (*arr)[i].name,
               &((*arr)[i].age),
               &((*arr)[i].height),
               &((*arr)[i].weight));
    }
    fclose(fp);
}

float getWeightOfYoungest(struct person arr[], int n) {
    int youngestAge = arr[0].age;
    int index = 0;
    for (int i = 1; i < n; i++) {
        if (arr[i].age < youngestAge) {
            youngestAge = arr[i].age;
            index = i;
        }
    }
    return arr[index].weight * 0.453592; 
}

void insertIntoMinHeap(struct person **arr, int *n) {
    struct person newP;
    printf("Enter ID Name Age Height Weight: ");
    scanf("%d %s %d %d %d", &newP.id, newP.name, &newP.age, &newP.height, &newP.weight);

    *arr = realloc(*arr, (*n + 1) * sizeof(struct person));
    (*arr)[*n] = newP;
    (*n)++;
    createMinHeapByAge(*arr, *n);
}

void deleteOldestFromMinHeap(struct person **arr, int *n) {
    if (*n == 0) return;

    int oldestIdx = 0;
    for (int i = 1; i < *n; i++) {
        if ((*arr)[i].age > (*arr)[oldestIdx].age) {
            oldestIdx = i;
        }
    }
    (*arr)[oldestIdx] = (*arr)[*n - 1];
    (*n)--;
    *arr = realloc(*arr, (*n) * sizeof(struct person));
    createMinHeapByAge(*arr, *n);
}

int main() {
    struct person *persons = NULL;
    int n = 0, choice;

    char filename[50] = "Insert.dat"; 

    do {
        printf("\nMAIN MENU (HEAP)\n");
        printf("1. Read Data\n");
        printf("2. Create a Min-heap based on the age\n");
        printf("3. Create a Max-heap based on the weight\n");
        printf("4. Display weight of the youngest person\n");
        printf("5. Insert a new person into the Min-heap\n");
        printf("6. Delete the oldest person\n");
        printf("7. Exit\n");
        printf("Enter option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                readDataFromFile(filename, &persons, &n);
                displayPersons(persons, n);
                break;
            case 2:
                createMinHeapByAge(persons, n);
                printf("\n--- Min-Heap by Age Created ---\n");
                displayPersons(persons, n);
                break;
            case 3:
                createMaxHeapByWeight(persons, n);
                printf("\n--- Max-Heap by Weight Created ---\n");
                displayPersons(persons, n);
                break;
            case 4:
                printf("Weight of youngest person: %.2f kg\n", getWeightOfYoungest(persons, n));
                break;
            case 5:
                insertIntoMinHeap(&persons, &n);
                displayPersons(persons, n);
                break;
            case 6:
                deleteOldestFromMinHeap(&persons, &n);
                displayPersons(persons, n);
                break;
            case 7:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 7);

    free(persons);
    return 0;
}
