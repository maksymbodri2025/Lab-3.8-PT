#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

struct Node {
    string word;
    Node* next;
    Node* prev;
    Node(string w) : word(w), next(nullptr), prev(nullptr) {}
};

void addNode(Node*& head, Node*& tail, string word) {
    Node* newNode = new Node(word);
    if (!head) {
        head = tail = newNode;
    }
    else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
}

int main() {
    Node* head = nullptr;
    Node* tail = nullptr;
    string filename = "input.txt";

    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Помилка: не вдалося відкрити файл " << filename << endl;
        return 1;
    }

    string word;
    while (file >> word) {
        addNode(head, tail, word);
    }
    file.close();

    if (!head) {
        cout << "Список порожній." << endl;
        return 0;
    }

    int countForward = 0;
    cout << "Слова на парних місцях (вперед): ";
    Node* current = head;
    int pos = 1;
    while (current) {
        if (pos % 2 == 0) {
            cout << current->word << " ";
            countForward++;
        }
        current = current->next;
        pos++;
    }
    cout << "\nКількість: " << countForward << endl;

    int countBackward = 0;
    cout << "\nСлова на непарних місцях (назад): ";
    current = tail;
    pos = 1;
    while (current) {
        if (pos % 2 != 0) {
            cout << current->word << " ";
            countBackward++;
        }
        current = current->prev;
        pos++;
    }
    cout << "\nКількість: " << countBackward << endl;

    while (head) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    return 0;
}