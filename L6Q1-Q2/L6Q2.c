#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

struct ListNode* newNode(int val) {
    struct ListNode* node = (struct ListNode*)malloc(sizeof(struct ListNode));
    node->val = val;
    node->next = NULL;
    return node;
}

void printList(struct ListNode* head) {
    while (head) {
        printf("%d ", head->val);
        head = head->next;
    }
    printf("\n");
}

// ----- Min-Heap -----
struct MinHeap {
    struct ListNode** arr;
    int size;
};

void swap(struct ListNode** a, struct ListNode** b) {
    struct ListNode* temp = *a;
    *a = *b;
    *b = temp;
}

void heapifyDown(struct MinHeap* heap, int i) {
    int smallest = i;
    int left = 2*i + 1;
    int right = 2*i + 2;

    if (left < heap->size && heap->arr[left]->val < heap->arr[smallest]->val)
        smallest = left;
    if (right < heap->size && heap->arr[right]->val < heap->arr[smallest]->val)
        smallest = right;

    if (smallest != i) {
        swap(&heap->arr[i], &heap->arr[smallest]);
        heapifyDown(heap, smallest);
    }
}

struct ListNode* extractMin(struct MinHeap* heap) {
    if (heap->size == 0) return NULL;
    struct ListNode* root = heap->arr[0];
    heap->arr[0] = heap->arr[heap->size - 1];
    heap->size--;
    heapifyDown(heap, 0);
    return root;
}

void insertHeap(struct MinHeap* heap, struct ListNode* node) {
    heap->arr[heap->size++] = node;
    int i = heap->size - 1;
    while (i != 0 && heap->arr[(i-1)/2]->val > heap->arr[i]->val) {
        swap(&heap->arr[i], &heap->arr[(i-1)/2]);
        i = (i-1)/2;
    }
}

struct ListNode* mergeKLists(struct ListNode** lists, int k) {
    struct MinHeap* heap = (struct MinHeap*)malloc(sizeof(struct MinHeap));
    heap->arr = (struct ListNode**)malloc(k * sizeof(struct ListNode*));
    heap->size = 0;

    for (int i = 0; i < k; i++) {
        if (lists[i]) insertHeap(heap, lists[i]);
    }

    struct ListNode dummy;
    struct ListNode* tail = &dummy;
    dummy.next = NULL;

    while (heap->size > 0) {
        struct ListNode* minNode = extractMin(heap);
        tail->next = minNode;
        tail = tail->next;
        if (minNode->next) {
            insertHeap(heap, minNode->next);
        }
    }

    return dummy.next;
}

int main() {
    int k;
    printf("Enter number of linked lists: ");
    scanf("%d", &k);

    struct ListNode** lists = (struct ListNode**)malloc(k * sizeof(struct ListNode*));

    for (int i = 0; i < k; i++) {
        int n;
        printf("Enter number of elements in list %d: ", i+1);
        scanf("%d", &n);

        struct ListNode* head = NULL, *tail = NULL;
        printf("Enter %d sorted elements: ", n);
        for (int j = 0; j < n; j++) {
            int val;
            scanf("%d", &val);
            struct ListNode* node = newNode(val);
            if (!head) head = tail = node;
            else {
                tail->next = node;
                tail = node;
            }
        }
        lists[i] = head;
    }

    struct ListNode* result = mergeKLists(lists, k);

    printf("Merged List: ");
    printList(result);

    return 0;
}
