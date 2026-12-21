#include "vector.h"

#include <string.h>

#define VECTOR_DEFAULT_SIZE_INCREMENT 10

void vector_init(vector *v, size_t elem_size) {
	v->data_size = elem_size;
	v->capacity = VECTOR_DEFAULT_SIZE_INCREMENT;
	v->data = malloc(v->capacity * v->data_size);
	v->allocated = 0;
}

void vector_push(vector *v, void *elem) {
	if (v->capacity <= v->allocated) {
		size_t new_cap = v->capacity ? v->capacity * 2 : VECTOR_DEFAULT_SIZE_INCREMENT;
		void *tmp = realloc(v->data, new_cap * v->data_size);
		if (!tmp) return;
		v->data = tmp;
		v->capacity = new_cap;
	}

	memcpy((char*)(v->data) + (v->allocated * v->data_size), elem, v->data_size);
	v->allocated++;
}

void vector_pop(vector *v) {
	v->allocated--;
}

void *vector_at(vector *v, size_t idx) {
	if (idx >= v->allocated) {
		return NULL;
	}
	return (char *)v->data + idx * v->data_size;
}

void vector_free(vector *v) {
	free(v->data);
}
