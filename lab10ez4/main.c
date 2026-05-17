#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 10

typedef struct Node {
    char key[50];
    char value[100];
    struct Node* next;
} Node;

Node* hashTable[TABLE_SIZE];

int hashFunction(char* key) {
    int hash = 0;
    for (int i = 0; key[i] != '\0'; i++) {
        hash = (hash + key[i]) % TABLE_SIZE;
    }
    return hash;
}

void insert(char* key, char* value) {
    int index = hashFunction(key);
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->key, key);
    strcpy(newNode->value, value);
    newNode->next = hashTable[index];
    hashTable[index] = newNode;
}

void search(char* key) {
    int index = hashFunction(key);
    Node* temp = hashTable[index];
    while (temp != NULL) {
        if (strcmp(temp->key, key) == 0) {
            printf("%s: %s\n", key, temp->value);
            return;
        }
        temp = temp->next;
    }
    printf("Cuvantul '%s' nu a fost gasit.\n", key);
}

void delete(char* key) {
    int index = hashFunction(key);
    Node* temp = hashTable[index];
    Node* prev = NULL;

    while (temp != NULL && strcmp(temp->key, key) != 0) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) return;

    if (prev == NULL) {
        hashTable[index] = temp->next;
    } else {
        prev->next = temp->next;
    }
    free(temp);
}

int main() {
    for(int i=0; i<TABLE_SIZE; i++) hashTable[i] = NULL;

    insert("algoritm", "Set de pasi pentru a rezolva o problema.");
    insert("hash", "Functie care mapeaza date.");

    search("algoritm");
    delete("algoritm");
    search("algoritm");

    return 0;
}