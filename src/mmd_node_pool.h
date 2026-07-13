#ifndef MMD_NODE_POOL_LIBMULTIMARKDOWN7_H
#define MMD_NODE_POOL_LIBMULTIMARKDOWN7_H


#if (defined(__WIN32) || defined(__WIN32__) || defined(_MSC_VER))
#else
	#include <pthread.h>
#endif


#include "libMultiMarkdown7.h"
#include "stack.h"

struct mmd_node_pool {
	int					slab_capacity;
	stack *				slabs;
	void *				next;
	void *				end;

#if (defined(__WIN32) || defined(__WIN32__) || defined(_MSC_VER))
#else
	pthread_mutex_t		mutex;
#endif
};


typedef struct mmd_node_pool mmd_node_pool;


mmd_node_pool * mmd_node_pool_new(int startingCapacity);

/// Free the existing slabs, but leave slab_capacity at current value.
/// If an object pool is reused it will then allocate larger slabs to begin with.
void mmd_node_pool_drain(mmd_node_pool * self);

void mmd_node_pool_free(mmd_node_pool * p);

mmd_node * mmd_node_pool_allocate(mmd_node_pool * p);

#endif
