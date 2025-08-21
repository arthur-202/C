#include <stdio.h>
#include <stdlib.h>

typedef struct {
	int *data;
	size_t size;
	size_t capacity;
} vector;

void vector_init(vector *v) {
    v->size = 0;
    v->capacity = 2;           
    v->data = malloc(v->capacity * sizeof(int));
    if (v->data == NULL) {
        perror("malloc failed");
        exit(1);
    }
}


void vector_push_back(vector *v, int value) {
    if (v->size >= v->capacity) {
        v->capacity *= 2;
        int *new_data = realloc(v->data, v->capacity * sizeof(int));
        
        if (new_data == NULL) {
            perror("Realloc failed");
            free(v->data);
            exit(1);
        }
        
        v->data = new_data;
    }
    v->data[v->size++] = value;
}

int vector_get(vector *v, size_t index) {
    if (index >= v->size) {
        fprintf(stderr, "Index out of bounds\n");
        exit(1);
    }
    return v->data[index];
}

void vector_pop_back(vector *v) {
    if (v->size > 0)
        v->size--;
}

void vector_free(vector *v) {
    free(v->data);
    v->data = NULL;
    v->size = 0;
    v->capacity = 0;
}

int main() {
    vector v;
    vector_init(&v);

    for (int i = 0; i < 10; i++)
        vector_push_back(&v, i * 2);

    for (size_t i = 0; i < v.size; i++)
        printf("%d ", vector_get(&v, i));
    printf("\n");

    vector_free(&v);
    return 0;
}

