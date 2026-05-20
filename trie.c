#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define ALPHABET_SIZE 26

struct trie_node {
    bool is_end;
    struct trie_node *children[ALPHABET_SIZE];
};

struct trie_node *create_node(){
    struct trie_node *new_node = (struct trie_node *)malloc(sizeof(struct trie_node));
    if (new_node) {
        new_node->is_end = false;
        for (int i = 0; i < ALPHABET_SIZE; i++) {
            new_node->children[i] = NULL;
        }
    }
    return new_node;
}

void insert(struct trie_node *root, char *word){ // eg try
    struct trie_node *current = root;
    for (int i=0; word[i] != '\0'; i++){
        int index = word[i] - 'a';
        if (current->children[index] == NULL){
            current->children[index] = create_node();
        }
        current = current->children[index];
    }
    current->is_end = true;
}

bool search(struct trie_node *root, char *word){  // eg try
    struct trie_node *current = root;
    for (int i=0; word[i]!='\0'; i++){
        int index = word[i] - 'a';
        if (current->children[index] == NULL) return false;
        current = current->children[index];
    }
    return (current != NULL && current->is_end == true);
}

void display(struct trie_node *root, char *prefix, int level){
    if (root->is_end){
        prefix[level] = '\0';
        printf("%s\n", prefix);
    }

    for (int i=0; i<ALPHABET_SIZE; i++){
        if (root->children[i] != NULL){
            prefix[level] = i + 'a';
            display(root->children[i], prefix, level+1);
        }
    }
}

int main(){
    struct trie_node *root = create_node();
    insert(root, "cat");
    insert(root, "cats");
    insert(root, "try");
    insert(root, "trys");

    char buffer[100];
    display(root, buffer, 0);

}