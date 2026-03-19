#include <iostream>
using namespace std;

// Структура вузла двонаправленого списку
struct Node {
    int data;
    Node* prev;
    Node* next;
};

// Функція створення нового вузла
Node* createNode(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->prev = nullptr;
    newNode->next = nullptr;
    return newNode;
}

// Функція додавання елемента в кінець списку
void appendNode(Node*& head, Node*& tail, int value) {
    Node* newNode = createNode(value);
    if (!head) {
        head = tail = newNode;
    }
    else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
}

// Функція друку списку
void printList(Node* head) {
    Node* current = head;
    while (current) {
        cout << current->data << " ";
        current = current->next;
    }
    cout << endl;
}

// Функція дублювання елементів із заданим значенням
void duplicateByValue(Node*& head, Node*& tail, int targetValue) {
    Node* current = head;
    while (current) {
        if (current->data == targetValue) {
            Node* duplicate = createNode(targetValue);
            duplicate->next = current->next;
            duplicate->prev = current;
            if (current->next) {
                current->next->prev = duplicate;
            }
            else {
                tail = duplicate; // якщо дублюємо останній елемент
            }
            current->next = duplicate;
            current = duplicate->next; // пересуваємось далі
        }
        else {
            current = current->next;
        }
    }
}

// Функція очищення пам’яті
void freeList(Node*& head) {
    Node* current = head;
    while (current) {
        Node* temp = current;
        current = current->next;
        delete temp;
    }
    head = nullptr;
}

int main() {
    Node* head = nullptr;
    Node* tail = nullptr;

    int n;
    cout << "Enter the number of list elements: ";
    cin >> n;

    cout << "Enter the list elements: ";
    for (int i = 0; i < n; i++) {
        int value;
        cin >> value;
        appendNode(head, tail, value);
    }

    cout << "Initial list: ";
    printList(head);

    int target;
    cout << "Enter the value to duplicate: ";
    cin >> target;

    duplicateByValue(head, tail, target);

    cout << "List after duplication:";
    printList(head);

    freeList(head);
    return 0;
}