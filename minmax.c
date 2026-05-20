#include <stdio.h>
#include <stdlib.h>

#define MAX_CAPACITY 100

typedef struct priority_queue{
    int current_index;
    int array[MAX_CAPACITY];
} priority_queue;

void swap(int *a, int *b){
    int c = *b;
    *b = *a;
    *a = c;
}

void insert(priority_queue *pq, int data){
    if (pq->current_index == MAX_CAPACITY) return;
    
    // put it in the last
    int current_index = pq->current_index;
    pq->current_index++;
    pq->array[current_index] = data;

    // sink up to see if parent is less
    int parent_index = (current_index - 1)/2;
    while (current_index != 0 && pq->array[parent_index] > pq->array[current_index]){
        swap(&pq->array[current_index], &pq->array[parent_index]);
        current_index = parent_index;
        parent_index = (current_index - 1)/2;
    }
}

void sinkdown(priority_queue *pq, int parent_index){
    int best_index = parent_index;
    int left_child = parent_index * 2 + 1;
    int right_child = parent_index * 2 + 2;

    if (left_child < pq->current_index && pq->array[left_child] < pq->array[best_index]){
        best_index = left_child;
    }
    if (right_child < pq->current_index && pq->array[right_child] < pq->array[best_index]){
        best_index = right_child;
    }
    if (best_index != parent_index){
        swap(&pq->array[best_index], &pq->array[parent_index]);
        sinkdown(pq, best_index);
    }
}

int extract_min(priority_queue *pq){
    // if no element, return -1
    if (pq->current_index <= 0) return -1;
    // if only one element return it
    if (pq->current_index == 1) {
        pq->current_index--;
        return pq->array[0];
    }

    int min_value = pq->array[0];
    pq->array[0] = pq->array[pq->current_index-1];
    pq->current_index--;
    sinkdown(pq, 0);
    return min_value;
}

int main(){
    priority_queue *pq = (priority_queue *)malloc(sizeof(priority_queue));

    insert(pq, 6);
    insert(pq, 3);
    insert(pq, 4);
    insert(pq, 7);
    insert(pq, 1);
    insert(pq, 8);
    insert(pq, 5);

    printf("%d", extract_min(pq));

}