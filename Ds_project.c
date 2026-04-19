#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 100

// Cabin Structure
struct Cabin {
    int roomNumber;
    int isBooked; // 0 for available, 1 for booked
};

struct Patient {
    int id;
    char name[50];
    int priority;
    char arrivalTime[15];
    int assignedCabin; // To track which cabin the patient is in
};

struct Queue {
    struct Patient arr[MAX];
    int front, rear;
};

void initQueue(struct Queue *q) {
    q->front = q->rear = -1;
}

int isEmptyQueue(struct Queue *q) {
    return q->front == -1;
}

void enqueue(struct Queue *q, struct Patient p) {
    if (q->rear == MAX - 1) return;
    if (q->front == -1) q->front = 0;
    q->arr[++q->rear] = p;
}

struct Patient dequeue(struct Queue *q) {
    struct Patient p = {-1, "", -1, "", -1};
    if (isEmptyQueue(q)) return p;
    p = q->arr[q->front];
    if (q->front == q->rear)
        q->front = q->rear = -1;
    else
        q->front++;
    return p;
}

// ===== HEAP =====
struct Heap {
    struct Patient arr[MAX];
    int size;
};

void initHeap(struct Heap *h) {
    h->size = 0;
}

void swap(struct Patient *a, struct Patient *b) {
    struct Patient t = *a;
    *a = *b;
    *b = t;
}

void heapifyUp(struct Heap *h, int i) {
    while (i > 0 && h->arr[(i - 1) / 2].priority > h->arr[i].priority) {
        swap(&h->arr[i], &h->arr[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

void heapifyDown(struct Heap *h, int i) {
    int smallest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;
    if (l < h->size && h->arr[l].priority < h->arr[smallest].priority)
        smallest = l;
    if (r < h->size && h->arr[r].priority < h->arr[smallest].priority)
        smallest = r;
    if (smallest != i) {
        swap(&h->arr[i], &h->arr[smallest]);
        heapifyDown(h, smallest);
    }
}

void insertHeap(struct Heap *h, struct Patient p) {
    if (h->size == MAX) return;
    h->arr[h->size] = p;
    heapifyUp(h, h->size);
    h->size++;
}

// ===== CABIN FUNCTIONS =====
void showCabins(struct Cabin cabins[]) {
    printf("\n--- Cabin Status ---\n");
    for (int i = 0; i < 5; i++) {
        printf("Cabin %d: %s\n", cabins[i].roomNumber, cabins[i].isBooked ? "Booked" : "Available");
    }
}

int bookFirstAvailableCabin(struct Cabin cabins[]) {
    for (int i = 0; i < 5; i++) {
        if (cabins[i].isBooked == 0) {
            cabins[i].isBooked = 1;
            return cabins[i].roomNumber;
        }
    }
    return -1; // No cabins available
}

void releaseCabin(struct Cabin cabins[], int roomNum) {
    for (int i = 0; i < 5; i++) {
        if (cabins[i].roomNumber == roomNum) {
            cabins[i].isBooked = 0;
            break;
        }
    }
}

// ===== HELPER: BANGLADESH TIME (GMT+6) =====
void getCurrentTime(char *buffer) {
    time_t rawtime;
    struct tm *timeinfo;
    time(&rawtime);
    rawtime += 21600; 
    timeinfo = gmtime(&rawtime);
    strftime(buffer, 15, "%I:%M %p", timeinfo);
}

// ===== FUNCTIONS =====
void showAll(struct Queue *q, struct Heap *h) {
    printf("\n--- Emergency Patients ---\n");
    for (int i = 0; i < h->size; i++)
        printf("ID:%d | Name:%s | Cabin:%d | Added: %s\n", h->arr[i].id, h->arr[i].name, h->arr[i].assignedCabin, h->arr[i].arrivalTime);

    printf("\n--- Normal Patients ---\n");
    for (int i = q->front; i <= q->rear && q->front != -1; i++)
        printf("ID:%d | Name:%s | Cabin:%d | Added: %s\n", q->arr[i].id, q->arr[i].name, q->arr[i].assignedCabin, q->arr[i].arrivalTime);
}

void searchPatient(struct Queue *q, struct Heap *h) {
    int id;
    printf("Enter ID to search: ");
    scanf("%d", &id);
    for (int i = 0; i < h->size; i++) {
        if (h->arr[i].id == id) {
            printf("Found in Emergency: %s (Cabin: %d, Added at %s)\n", h->arr[i].name, h->arr[i].assignedCabin, h->arr[i].arrivalTime);
            return;
        }
    }
    for (int i = q->front; i <= q->rear && q->front != -1; i++) {
        if (q->arr[i].id == id) {
            printf("Found in Normal: %s (Cabin: %d, Added at %s)\n", q->arr[i].name, q->arr[i].assignedCabin, q->arr[i].arrivalTime);
            return;
        }
    }
    printf("Patient Not Found!\n");
}

void deletePatient(struct Queue *q, struct Heap *h, struct Cabin cabins[]) {
    int id;
    printf("Enter ID to delete: ");
    scanf("%d", &id);
    for (int i = 0; i < h->size; i++) {
        if (h->arr[i].id == id) {
            releaseCabin(cabins, h->arr[i].assignedCabin);
            h->arr[i] = h->arr[h->size - 1];
            h->size--;
            heapifyDown(h, i);
            printf("Deleted from Emergency and Cabin Released.\n");
            return;
        }
    }
    for (int i = q->front; i <= q->rear && q->front != -1; i++) {
        if (q->arr[i].id == id) {
            releaseCabin(cabins, q->arr[i].assignedCabin);
            for (int j = i; j < q->rear; j++) q->arr[j] = q->arr[j + 1];
            q->rear--;
            if (q->rear < q->front) q->front = q->rear = -1;
            printf("Deleted from Normal and Cabin Released.\n");
            return;
        }
    }
    printf("Not Found!\n");
}

void assignPatient(struct Queue *q, struct Heap *h, struct Cabin cabins[]) {
    struct Patient p;
    char serveTime[15];

    if (h->size > 0) {
        p = h->arr[0];
        h->arr[0] = h->arr[h->size - 1];
        h->size--;
        heapifyDown(h, 0);
        getCurrentTime(serveTime);
        printf("\nServing Emergency Patient\n");
    } else if (!isEmptyQueue(q)) {
        p = dequeue(q);
        getCurrentTime(serveTime);
        printf("\nServing Normal Patient\n");
    } else {
        printf("\nNo patients in waiting list!\n");
        return;
    }

    // Release cabin when served
    releaseCabin(cabins, p.assignedCabin);
    printf("Name : %s\n", p.name);
    printf("ID : %d\n", p.id);
    printf("Served from Cabin: %d\n", p.assignedCabin);
    printf("Serve Time: %s\n", serveTime);
    printf("Cabin %d is now Available.\n", p.assignedCabin);
}

// ===== MAIN =====
int main() {
    struct Queue q;
    struct Heap h;
    struct Cabin cabins[5] = {{1001, 0}, {1002, 0}, {1003, 0}, {1004, 0}, {1005, 0}};

    initQueue(&q);
    initHeap(&h);

    int choice;
    while (1) {
        printf("\n--- Hospital Management System ---");
        printf("\n1. Add Patient\n2. Serve Patient\n3. Show All Patients\n4. Search Patient\n5. Delete Patient\n6. Patient Cost\n7. Show Cabin\n8. Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) break;

        if (choice == 1) {
            struct Patient p;
            int cabinNum = bookFirstAvailableCabin(cabins);
            if (cabinNum == -1) {
                printf("\nNo cabins available! Cannot add patient.\n");
                continue;
            }
            
            printf("Enter ID: "); scanf("%d", &p.id);
            printf("Enter Name: "); scanf("%s", p.name);
            printf("Priority (1=Emergency, 2=Normal): "); scanf("%d", &p.priority);
            p.assignedCabin = cabinNum;

            getCurrentTime(p.arrivalTime);

            if (p.priority == 1) insertHeap(&h, p);
            else enqueue(&q, p);

            printf("\n--- Patient Added Successfully ---\n");
            printf("Id: %d | Name: %s | Status: %s | Cabin: %d | Time: %s\n", 
                    p.id, p.name, (p.priority == 1 ? "Emergency" : "Normal"), p.assignedCabin, p.arrivalTime);

        } else if (choice == 2) assignPatient(&q, &h, cabins);
        else if (choice == 3) showAll(&q, &h);
        else if (choice == 4) searchPatient(&q, &h);
        else if (choice == 5) deletePatient(&q, &h, cabins);
        else if (choice == 6) {
            double total = 0, amount;
            int costChoice;
            while (1) {
                printf("\n1. Add Cabin Bill\n2. Add Doctor Bill\n3. Add Blood Bill\n4. Add OT Bill\n5. Add X-ray Bill\n6. Add Medicine Bill\n7. Calculate\nChoice: ");
                scanf("%d", &costChoice);
                if (costChoice >= 1 && costChoice <= 6) {
                    printf("Enter your amount: ");
                    scanf("%lf", &amount);
                    total += amount;
                } else if (costChoice == 7) {
                    printf("Total amount: %.2lf\n", total);
                    break;
                } else {
                    printf("Invalid Choice!\n");
                }
            }
        } else if (choice == 7) {
            showCabins(cabins);
        } else if (choice == 8) break;
    }
    return 0;
}
