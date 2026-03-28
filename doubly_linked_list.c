#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
};

struct Node *head = NULL;

struct Node* createNode(int data);
void insert(int data);
void insertAfter(int newData, int prevData);
void deleteNode(int data);
void printForward();
void printReverse();

struct Node* createNode(int data)
{
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory not allocated.\n");
        exit(1);
    }
    newNode->data = data;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

void insert(int data)
{
    struct Node *newNode = createNode(data);

    if (head == NULL) {
        head = newNode;
        return;
    }

    struct Node *temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
    newNode->prev = temp;
}

void insertAfter(int newData, int prevData)
{
    struct Node *temp = head;

    while (temp != NULL) {
        if (temp->data == prevData)
            break;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Node %d not found in the list.\n", prevData);
        return;
    }

    struct Node *newNode = createNode(newData);
    newNode->next = temp->next;
    newNode->prev = temp;

    if (temp->next != NULL)
        temp->next->prev = newNode;

    temp->next = newNode;
}

void deleteNode(int data)
{
    struct Node *temp = head;

    while (temp != NULL) {
        if (temp->data == data)
            break;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Node %d not found in the list.\n", data);
        return;
    }

    if (temp->prev != NULL)
        temp->prev->next = temp->next;
    else
        head = temp->next;

    if (temp->next != NULL)
        temp->next->prev = temp->prev;

    free(temp);
}

void printForward()
{
    struct Node *temp = head;
    printf("Linked List (Forward): ");
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

void printReverse()
{
    struct Node *temp = head;

    if (temp == NULL) {
        printf("Linked List (Reverse): \n");
        return;
    }

    while (temp->next != NULL) {
        temp = temp->next;
    }

    printf("Linked List (Reverse): ");
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->prev;
    }
    printf("\n");
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <text_file>\n", argv[0]);
        exit(1);
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        perror("open");
        exit(1);
    }

    char buf[4096];
    int n = read(fd, buf, sizeof(buf) - 1);
    if (n < 0) {
        perror("read");
        close(fd);
        exit(1);
    }
    buf[n] = '\0';
    close(fd);

    /* parse numbers and build the linked list */
    char token[32];
    int tlen = 0;
    int i;

    for (i = 0; i <= n; i++) {
        if (buf[i] == ' ' || buf[i] == '\n' || buf[i] == '\t' || buf[i] == '\r' || buf[i] == '\0') {
            if (tlen > 0) {
                token[tlen] = '\0';
                int num = atoi(token);
                insert(num);
                tlen = 0;
            }
        } else {
            if (tlen < 31)
                token[tlen++] = buf[i];
        }
    }

    printForward();

    int choice;
    int nodeNum, prevNum;

    while (1) {
        printf("\nWhat else do you want? To insert a new node, press 1, to insert a new node after a given node press 2, to delete a node press 3, to exit press 0.\n");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Insert your node number.\n");
            scanf("%d", &nodeNum);
            insert(nodeNum);
            printForward();
        }
        else if (choice == 2) {
            printf("Insert your new node number and previous node number.\n");
            scanf("%d %d", &nodeNum, &prevNum);
            insertAfter(nodeNum, prevNum);
            printForward();
        }
        else if (choice == 3) {
            printf("Insert the node number you want to delete.\n");
            scanf("%d", &nodeNum);
            deleteNode(nodeNum);
            printForward();
        }
        else if (choice == 0) {
            printForward();
            printReverse();
            break;
        }
        else {
            printf("Invalid choice. Try again.\n");
        }
    }

    struct Node *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }

    return 0;
}
