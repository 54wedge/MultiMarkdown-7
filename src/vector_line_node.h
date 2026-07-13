#ifndef VECTOR_LINE_NODE_LIBMULTIMARKDOWN7_H
#define VECTOR_LINE_NODE_LIBMULTIMARKDOWN7_H

#include "libMultiMarkdown7.h"

#if (defined(__WIN32) || defined(__WIN32__) || defined(_MSC_VER))
#else
	#include <pthread.h>
#endif


typedef struct {
	size_t				size;
	size_t				capacity;

#if (defined(__WIN32) || defined(__WIN32__) || defined(_MSC_VER))
#else
	pthread_mutex_t		mutex;
#endif

	mmd_line_node *		element;
} vector_line_node;


vector_line_node * vector_line_node_new(int startingCapacity);
void vector_line_node_free(vector_line_node * v);
void vector_line_node_add(vector_line_node * v, mmd_line_node l);
mmd_line_node vector_line_node_peek(vector_line_node * v);
mmd_line_node vector_line_node_peek_index(vector_line_node * v, size_t index);
void vector_line_node_describe(vector_line_node * self, FILE * stream);

#endif
