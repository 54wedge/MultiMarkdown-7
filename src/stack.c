// Support pthread recursive lock on Linux -- might need to be tweaked for other OS's
#if defined(__APPLE__)
#elif (defined(__WIN32) || defined(__WIN32__) || defined(_MSC_VER))
#else
	#define _GNU_SOURCE
#endif


#include <stdlib.h>
#include <string.h>

#if (defined(__WIN32) || defined(__WIN32__) || defined(_MSC_VER))
	#include <windows.h>
#endif

#include "stack.h"

#ifdef TEST
	#include "CuTest.h"
#endif

#define kStackStartingSize 64

// Multithreading safety (disabled for performance and should not be necessary)
#define lock	// pthread_mutex_lock(&self->mutex)
#define unlock	// pthread_mutex_unlock(&self->mutex)


/// Create a new stack with dynamic storage with an
/// initial capacity (0 to use default capacity)
stack * stack_new(int startingSize) {
	stack * s = malloc(sizeof(stack));

	if (s) {
		if (startingSize <= 0) {
			startingSize = kStackStartingSize;
		}

#if (defined(__WIN32) || defined(__WIN32__) || defined(_MSC_VER))
#elif defined(__APPLE__)
		s->mutex = (pthread_mutex_t) PTHREAD_RECURSIVE_MUTEX_INITIALIZER;
#else
		s->mutex = (pthread_mutex_t) PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;
#endif

		s->element = malloc(sizeof(stack_data_type) * startingSize);

		if (!s->element) {
			free(s);
			return NULL;
		}

		s->size = 0;
		s->capacity = startingSize;
	}

	return s;
}


/// Free the stack
void stack_free(stack * self) {
	if (self) {
		lock;

		free(self->element);

#if (defined(__WIN32) || defined(__WIN32__) || defined(_MSC_VER))
		// CloseHandle(&self->mutex);
#else
		pthread_mutex_destroy(&self->mutex);
#endif
		unlock;

		free(self);
	}
}


#ifdef TEST
void Test_stack_new(CuTest * tc) {
	stack * s = stack_new(0);
	CuAssertIntEquals(tc, kStackStartingSize, (int)s->capacity);
	CuAssertIntEquals(tc, 0, (int)s->size);
	stack_free(s);

	s = stack_new(-1);
	CuAssertIntEquals(tc, kStackStartingSize, (int)s->capacity);
	CuAssertIntEquals(tc, 0, (int)s->size);
	stack_free(s);

	s = stack_new(10);
	CuAssertIntEquals(tc, 10, (int)s->capacity);
	CuAssertIntEquals(tc, 0, (int)s->size);
	stack_free(s);
}

#endif


/// Add a new pointer to the stack
void stack_push(stack * self, stack_data_type element) {
	if (self) {
		lock;

		if (self->size == self->capacity) {
			self->capacity *= 2;
			self->element = realloc(self->element, self->capacity * sizeof(stack_data_type));
		}

		self->element[self->size++] = element;

		unlock;
	}
}


/// Pop the top item off the stack
stack_data_type stack_pop(stack * self) {
	stack_data_type last = NULL;

	if (self) {
		lock;

		last = stack_peek(self);

		if (self->size != 0) {
			self->size--;
		}

		unlock;
	}

	return last;
}


/// Peek at the top item on the stack
stack_data_type stack_peek(stack * self) {
	stack_data_type result = NULL;

	if (self) {
		lock;

		if (self->size > 0) {
			result = self->element[(self->size) - 1];
		}

		unlock;
	}

	return result;
}


/// Peek at a specific index in the stack
stack_data_type stack_peek_index(stack * self, size_t index) {
	stack_data_type result = NULL;

	if (self) {
		lock;

		if (index < self->size) {
			result = self->element[index];
		}

		unlock;
	}

	return result;
}


#ifdef TEST
void Test_stack_push_pop(CuTest * tc) {
	stack * s = stack_new(1);

	char * s1 = "foo";
	char * s2 = "bar";
	char * s3 = "bat";

	stack_push(s, s1);
	stack_push(s, s2);
	stack_push(s, s3);

	CuAssertIntEquals(tc, 3, (int)s->size);
	CuAssertIntEquals(tc, 4, (int)s->capacity);

	CuAssertStrEquals(tc, "bat", stack_peek(s));
	CuAssertStrEquals(tc, "foo", stack_peek_index(s, 0));

	CuAssertStrEquals(tc, "bat", stack_pop(s));
	CuAssertStrEquals(tc, "bar", stack_pop(s));
	CuAssertStrEquals(tc, "foo", stack_pop(s));

	CuAssertIntEquals(tc, 0, (int)s->size);

	stack_free(s);
}

#endif


/// Sort array using specified compare_function
void stack_sort(stack * self, int (* compare_function)(const void *, const void *)) {
	if (self) {
		lock;

		qsort(self->element, self->size, sizeof(stack_data_type), compare_function);

		unlock;
	}
}

