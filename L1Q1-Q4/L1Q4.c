#include <stdio.h>

void exchange(int *p, int *q) {
    int temp = *p;
    *p = *q;
    *q = temp;
}

void ROTATE_RIGHT(int *arr, int p2) {
    int i;
    for (i = p2 - 1; i > 0; i--) {
        exchange(&arr[i], &arr[i - 1]);
    }
}

int main() {
    int arr[9] = {11, 22, 33, 44, 55, 66, 77, 88, 99};

    printf("Before ROTATE: ");
    for (int i = 0; i < 9; i++) printf("%d ", arr[i]);
    printf("\n");

    ROTATE_RIGHT(arr, 5);

    printf("After  ROTATE: ");
    for (int i = 0; i < 9; i++) printf("%d ", arr[i]);
    printf("\n");

    return 0;
}
