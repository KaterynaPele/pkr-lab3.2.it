#include <iostream>
#include <vector>
#include <string>

struct Node {
    int value;
    Node* next;
};

Node* createNode(int value) {
    return new Node{ value, nullptr };
}

void appendNode(Node*& head, int value) {
    Node* newNode = createNode(value);

    if (head == nullptr) {
        head = newNode;
        return;
    }

    Node* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }
    current->next = newNode;
}

Node* buildListFromVector(const std::vector<int>& values) {
    Node* head = nullptr;
    for (int value : values) {
        appendNode(head, value);
    }
    return head;
}

void printList(const Node* head, const std::string& title) {
    std::cout << title;
    if (head == nullptr) {
        std::cout << "(empty)\n";
        return;
    }

    const Node* current = head;
    while (current != nullptr) {
        std::cout << current->value;
        if (current->next != nullptr) {
            std::cout << " -> ";
        }
        current = current->next;
    }
    std::cout << "\n";
}

Node* createEvenList(const Node* head) {
    Node* evenHead = nullptr;
    const Node* current = head;

    while (current != nullptr) {
        if (current->value % 2 == 0) {
            appendNode(evenHead, current->value);
        }
        current = current->next;
    }

    return evenHead;
}

bool findMaxValue(const Node* head, int& maxValue) {
    if (head == nullptr) {
        return false;
    }

    maxValue = head->value;
    const Node* current = head->next;

    while (current != nullptr) {
        if (current->value > maxValue) {
            maxValue = current->value;
        }
        current = current->next;
    }

    return true;
}

void reverseList(Node*& head) {
    Node* previous = nullptr;
    Node* current = head;

    while (current != nullptr) {
        Node* nextNode = current->next;
        current->next = previous;
        previous = current;
        current = nextNode;
    }

    head = previous;
}

void clearList(Node*& head) {
    while (head != nullptr) {
        Node* nodeToDelete = head;
        head = head->next;
        delete nodeToDelete;
    }
}

int main() {
    std::cout << "Singly Linked List Lab\n";
    std::cout << "Enter number of elements: ";

    int n = 0;
    std::cin >> n;

    if (n < 0) {
        std::cout << "Invalid size.\n";
        return 0;
    }

    std::vector<int> values(n);
    std::cout << "Enter " << n << " integer values:\n";
    for (int i = 0; i < n; ++i) {
        std::cin >> values[i];
    }

    Node* sourceList = buildListFromVector(values);
    printList(sourceList, "Source list: ");

    Node* evenList = createEvenList(sourceList);
    printList(evenList, "Even elements list: ");

    int maxValue = 0;
    if (findMaxValue(sourceList, maxValue)) {
        std::cout << "Maximum value in source list: " << maxValue << "\n";
    }
    else {
        std::cout << "Source list is empty. No maximum value.\n";
    }

    reverseList(sourceList);
    printList(sourceList, "Source list after reverse: ");

    clearList(sourceList);
    clearList(evenList);

    std::cout << "Memory cleared. Program finished.\n";
    return 0;
}