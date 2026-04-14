#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

struct Patient {
    int id;
    char name[50];
    int priority;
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
    struct Patient p = {-1,"",-1};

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
    while (i > 0 && h->arr[(i-1)/2].priority > h->arr[i].priority) {
        swap(&h->arr[i], &h->arr[(i-1)/2]);
        i = (i-1)/2;
    }
}

void heapifyDown(struct Heap *h, int i) {
    int smallest = i;
    int l = 2*i+1;
    int r = 2*i+2;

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


// ===== BST TIME SLOT =====

struct Node {
    int hour, minute;
    int available;
    struct Node *left, *right;
};

struct Node* createNode(int h, int m) {
    struct Node* n = (struct Node*)malloc(sizeof(struct Node));
    n->hour = h;
    n->minute = m;
    n->available = 1;
    n->left = n->right = NULL;
    return n;
}

int compareTime(int h1,int m1,int h2,int m2){
    if(h1!=h2) return h1-h2;
    return m1-m2;
}

struct Node* insert(struct Node* root, int h, int m) {
    if (!root) return createNode(h,m);

    if (compareTime(h,m,root->hour,root->minute)<0)
        root->left = insert(root->left,h,m);
    else if (compareTime(h,m,root->hour,root->minute)>0)
        root->right = insert(root->right,h,m);
    else
        printf("Time already exists!\n");

    return root;
}

void showSlots(struct Node* root) {
    if (!root) return;

    showSlots(root->left);
    printf("%02d:%02d (%s)\n", root->hour, root->minute,
           root->available ? "Available":"Booked");
    showSlots(root->right);
}

struct Node* findAvailable(struct Node* root) {
    if (!root) return NULL;

    struct Node* left = findAvailable(root->left);
    if (left) return left;

    if (root->available) return root;

    return findAvailable(root->right);
}

struct Node* findMax(struct Node* root){
    while(root && root->right)
        root = root->right;
    return root;
}


// ===== EXTRA FEATURES =====

void showAll(struct Queue *q, struct Heap *h) {
    printf("\nEmergency:\n");
    for(int i=0;i<h->size;i++)
        printf("ID:%d Name:%s\n",h->arr[i].id,h->arr[i].name);

    printf("\nNormal:\n");
    for(int i=q->front;i<=q->rear && q->front!=-1;i++)
        printf("ID:%d Name:%s\n",q->arr[i].id,q->arr[i].name);
}

void searchPatient(struct Queue *q, struct Heap *h) {
    int id;
    printf("Enter ID: ");
    scanf("%d",&id);

    for(int i=0;i<h->size;i++)
        if(h->arr[i].id==id){
            printf("Found in Emergency: %s\n",h->arr[i].name);
            return;
        }

    for(int i=q->front;i<=q->rear && q->front!=-1;i++)
        if(q->arr[i].id==id){
            printf("Found in Normal: %s\n",q->arr[i].name);
            return;
        }

    printf("Not Found!\n");
}

void deletePatient(struct Queue *q, struct Heap *h) {
    int id;
    printf("Enter ID: ");
    scanf("%d",&id);

    for(int i=0;i<h->size;i++){
        if(h->arr[i].id==id){
            h->arr[i]=h->arr[h->size-1];
            h->size--;
            heapifyDown(h,i);
            printf("Deleted from Emergency\n");
            return;
        }
    }

    for(int i=q->front;i<=q->rear && q->front!=-1;i++){
        if(q->arr[i].id==id){
            for(int j=i;j<q->rear;j++)
                q->arr[j]=q->arr[j+1];
            q->rear--;
            printf("Deleted from Normal\n");
            return;
        }
    }

    printf("Not Found!\n");
}


// ===== SERVE =====

void assignPatient(struct Queue *q, struct Heap *h, struct Node *schedule) {
    struct Patient p;

    if (h->size > 0) {
        p = h->arr[0];
        h->arr[0] = h->arr[h->size-1];
        h->size--;
        heapifyDown(h,0);
        printf("Emergency Served: %s\n", p.name);
    }
    else if (!isEmptyQueue(q)) {
        p = dequeue(q);
        printf("Normal Served: %s\n", p.name);
    }
    else {
        printf("No Patient!\n");
        return;
    }

    struct Node* slot = findAvailable(schedule);

    if (slot) {
        slot->available = 0;
        printf("Time: %02d:%02d\n", slot->hour, slot->minute);
    }
    else {
        printf("No Slot!\n");
    }
}


// ===== MAIN =====

int main() {
    struct Queue q;
    struct Heap h;
    struct Node* schedule = NULL;

    initQueue(&q);
    initHeap(&h);

    // Initial time slots
    schedule = insert(schedule,10,10);
    schedule = insert(schedule,10,20);
    schedule = insert(schedule,10,30);
    schedule = insert(schedule,10,40);

    int choice;

    while(1){
        printf("\n1. Add Patient");
        printf("\n2. Serve Patient");
        printf("\n3. Show All Patients");
        printf("\n4. Search Patient");
        printf("\n5. Delete Patient");
        printf("\n6. Show Available Time");
        printf("\n7. Add Time");
        printf("\n8. Exit");
        printf("\nChoice: ");

        scanf("%d",&choice);

        if(choice==1){
            struct Patient p;
            printf("ID: "); scanf("%d",&p.id);
            printf("Name: "); scanf("%s",p.name);
            printf("Priority (1=Emergency,2=Normal): ");
            scanf("%d",&p.priority);

            if(p.priority==1)
                insertHeap(&h,p);
            else
                enqueue(&q,p);
        }

        else if(choice==2)
            assignPatient(&q,&h,schedule);

        else if(choice==3)
            showAll(&q,&h);

        else if(choice==4)
            searchPatient(&q,&h);

        else if(choice==5)
            deletePatient(&q,&h);

        else if(choice==6)
            showSlots(schedule);

        else if(choice==7){
            int h1,m1;
            printf("Enter time (HH MM): ");
            scanf("%d %d",&h1,&m1);

            struct Node* maxNode = findMax(schedule);

            if(maxNode && compareTime(h1,m1,maxNode->hour,maxNode->minute)<=0)
                printf("Must be greater than last time!\n");
            else
                schedule = insert(schedule,h1,m1);
        }

        else break;
    }

    return 0;
} 

