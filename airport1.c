#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50

// ---------------------- Passenger Structure ----------------------
typedef struct {
    char name[30];
    int flightNo;
    int classType; // 1 = First, 2 = Business, 3 = Economy
} Passenger;

// ---------------------- SIMPLE QUEUE (Linear DS) ----------------------
typedef struct {
    Passenger data[MAX];
    int front, rear;
} Queue;

void initQueue(Queue *q) {
    q->front = q->rear = -1;
}

int isEmptyQueue(Queue *q) {
    return q->front == -1;
}

int isFullQueue(Queue *q) {
    return q->rear == MAX - 1;
}

void enqueue(Queue *q, Passenger p) {
    if (isFullQueue(q)) {
        printf("\nQueue is full!");
        return;
    }
    if (isEmptyQueue(q))
        q->front = 0;

    q->rear++;
    q->data[q->rear] = p;
}

Passenger dequeue(Queue *q) {
    Passenger p = {"", 0, 0};   //Return empty passenger if queue is empty
    if (isEmptyQueue(q)) {
        printf("\nQueue is empty!");
        return p;
    }
    p = q->data[q->front];

    if (q->front == q->rear)
        q->front = q->rear = -1;
    else
        q->front++;

    return p;
}

void displayQueue(Queue *q) {
    if (isEmptyQueue(q)) {
        printf("\nQueue is empty.\n");
        return;
    }
    printf("\nProcessing Queue:\n");
    for (int i = q->front; i <= q->rear; i++) {
        char *cls = (q->data[i].classType == 1) ? "First Class" :
                    (q->data[i].classType == 2) ? "Business Class" :
                                                  "Economy Class";
        printf("Name: %s | Flight: %d | Class: %s\n",
               q->data[i].name, q->data[i].flightNo, cls);
    }
}

// ---------------------- MIN HEAP (Priority Queue - Non Linear DS) ----------------------
typedef struct {
    Passenger heap[MAX];
    int size;
} MinHeap;

void initHeap(MinHeap *h) {
    h->size = 0;
}

void swap(Passenger *a, Passenger *b) {
    Passenger temp = *a;
    *a = *b;
    *b = temp;
}

void heapifyUp(MinHeap *h, int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;

        if (h->heap[parent].classType <= h->heap[index].classType)
            break;

        swap(&h->heap[parent], &h->heap[index]);
        index = parent;
    }
}

void heapifyDown(MinHeap *h, int index) {
    int smallest = index;

    while (1) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;

        if (left < h->size && h->heap[left].classType < h->heap[smallest].classType)
            smallest = left;

        if (right < h->size && h->heap[right].classType < h->heap[smallest].classType)
            smallest = right;

        if (smallest == index)
            break;

        swap(&h->heap[index], &h->heap[smallest]);
        index = smallest;
    }
}

void insertHeap(MinHeap *h, Passenger p) {
    if (h->size == MAX) {
        printf("\nBoarding heap is full!");
        return;
    }
    h->heap[h->size] = p;
    heapifyUp(h, h->size);
    h->size++;
}

Passenger extractMin(MinHeap *h) {
    Passenger p = {"", 0, 0};
    if (h->size == 0) {
        printf("\nNo passengers waiting for boarding.");
        return p;
    }

    p = h->heap[0];
    h->heap[0] = h->heap[h->size - 1];
    h->size--;

    heapifyDown(h, 0);

    return p;
}

void displayHeap(MinHeap *h) {
    if (h->size == 0) {
        printf("\nNo passengers in boarding queue.\n");
        return;
    }

    printf("\nBoarding Priority Queue (Min-Heap):\n");
    for (int i = 0; i < h->size; i++) {
        char *cls = (h->heap[i].classType == 1) ? "First Class" :
                    (h->heap[i].classType == 2) ? "Business Class" :
                                                  "Economy Class";

        printf("Name: %s | Flight: %d | Class: %s\n",
               h->heap[i].name, h->heap[i].flightNo, cls);
    }
}

// ---------------------- MAIN SIMULATION ----------------------
int main() {
    Queue processQueue;
    MinHeap boarding;
    Passenger p;
    int choice;

    initQueue(&processQueue);
    initHeap(&boarding);

    printf("\n=== AIRPORT SIMULATION SYSTEM (Queue + Min-Heap) ===\n");

    while (1) {
        printf("\n1. New Passenger Arrival");
        printf("\n2. Process Check-in & Security");
        printf("\n3. Add to Boarding (Priority Queue)");
        printf("\n4. Board a Passenger");
        printf("\n5. Display System Status");
        printf("\n6. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
        case 1:
            printf("Enter passenger name: ");
            gets(p.name);
            printf("Enter flight number: ");
            scanf("%d", &p.flightNo);
            printf("Enter class (1=First, 2=Business, 3=Economy): ");
            scanf("%d", &p.classType);

            enqueue(&processQueue, p);
            printf("Passenger added to processing queue.\n");
            break;

        case 2:
            if (!isEmptyQueue(&processQueue)) {
                p = dequeue(&processQueue);
                printf("Passenger %s completed check-in & security.\n", p.name);
                insertHeap(&boarding, p);
            } else {
                printf("No passengers in processing queue.\n");
            }
            break;

        case 3:
            printf("This happens automatically after security.\n");
            break;

        case 4:
            if (boarding.size > 0) {
                p = extractMin(&boarding);
                char *cls = (p.classType == 1) ? "First Class" :
                            (p.classType == 2) ? "Business Class" :
                                                  "Economy Class";
                printf("Passenger %s boarded Flight %d (%s).\n",
                       p.name, p.flightNo, cls);
            } else {
                printf("No passengers ready to board.\n");
            }
            break;

        case 5:
            printf("\n--- SYSTEM STATUS ---");
            displayQueue(&processQueue);
            displayHeap(&boarding);
            break;

        case 6:
            printf("\nSimulation ended. Have a safe flight!\n");
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}