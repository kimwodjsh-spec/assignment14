#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
} Node;

Node* head = NULL;
int count = 0;

Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));

    newNode->data = data;
    newNode->prev = newNode;
    newNode->next = newNode;

    return newNode;
}

void addFront(int data) {
    Node* newNode = createNode(data);

    if (head == NULL) {
        head = newNode;
    }
    else {
        Node* tail = head->prev;

        newNode->next = head;
        newNode->prev = tail;

        tail->next = newNode;
        head->prev = newNode;

        head = newNode;
    }

    count++;
}

void addBack(int data) {
    Node* newNode = createNode(data);

    if (head == NULL) {
        head = newNode;
    }
    else {
        Node* tail = head->prev;

        newNode->next = head;
        newNode->prev = tail;

        tail->next = newNode;
        head->prev = newNode;
    }

    count++;
}

void addPosition(int pos, int data) {
    if (pos < 0 || pos > count) {
        printf("Invalid position\n");
        return;
    }

    if (pos == 0) {
        addFront(data);
        return;
    }

    if (pos == count) {
        addBack(data);
        return;
    }

    Node* newNode = createNode(data);
    Node* cur = head;

    for (int i = 0; i < pos; i++) {
        cur = cur->next;
    }

    newNode->next = cur;
    newNode->prev = cur->prev;

    cur->prev->next = newNode;
    cur->prev = newNode;

    count++;
}

void deletePosition(int pos) {
    if (head == NULL || pos < 0 || pos >= count) {
        printf("Invalid position\n");
        return;
    }

    Node* del = head;

    for (int i = 0; i < pos; i++) {
        del = del->next;
    }

    printf("Deleted: %d\n", del->data);

    if (count == 1) {
        free(del);
        head = NULL;
    }
    else {
        del->prev->next = del->next;
        del->next->prev = del->prev;

        if (del == head) {
            head = del->next;
        }

        free(del);
    }

    count--;
}

void printList() {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    Node* cur = head;

    do {
        printf("%d ", cur->data);
        cur = cur->next;
    } while (cur != head);

    printf("\n");
}

void printCount() {
    printf("Node count: %d\n", count);
}

void destroyList() {
    if (head == NULL) {
        return;
    }

    Node* cur = head->next;

    while (cur != head) {
        Node* temp = cur;
        cur = cur->next;
        free(temp);
    }

    free(head);
    head = NULL;
    count = 0;
}

int main() {
    int menu;
    int data;
    int pos;

    while (1) {
        printf("\n");
        printf("1. Add Front\n");
        printf("2. Add Back\n");
        printf("3. Add Position\n");
        printf("4. Delete Position\n");
        printf("5. Print List\n");
        printf("6. Print Count\n");
        printf("0. Exit\n");
        printf("Select: ");
        scanf("%d", &menu);

        switch (menu) {
        case 1:
            printf("Input: ");
            scanf("%d", &data);
            addFront(data);
            break;

        case 2:
            printf("Input: ");
            scanf("%d", &data);
            addBack(data);
            break;

        case 3:
            printf("Position: ");
            scanf("%d", &pos);

            printf("Input: ");
            scanf("%d", &data);

            addPosition(pos, data);
            break;

        case 4:
            printf("Position: ");
            scanf("%d", &pos);

            deletePosition(pos);
            break;

        case 5:
            printList();
            break;

        case 6:
            printCount();
            break;

        case 0:
            destroyList();
            printf("Program End\n");
            return 0;

        default:
            printf("Invalid Menu\n");
        }
    }

    return 0;
}