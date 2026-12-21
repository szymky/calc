
#if !defined(CALC_UTILS_H)
#define CALC_UTILS_H

#include <stdio.h>

#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>

static inline size_t 
fsize(FILE *fp) {
	struct stat st;
	fstat(fileno(fp), &st);
	return st.st_size;
}

#endif
