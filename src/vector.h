#if !defined(CALC_VECTOR_H)
#define CALC_VECTOR_H

#include <stdlib.h>
typedef struct vector vector;
struct vector {
	void *data;	
	size_t data_size;
	
	size_t capacity;
	size_t allocated;
};

void vector_init(vector *, size_t);
void vector_push(vector *, void *);

void vector_pop(vector *);
void *vector_at(vector *, size_t);

void vector_free(vector *);
#endif
