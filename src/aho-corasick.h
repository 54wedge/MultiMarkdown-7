#ifndef AHO_CORASICK_H
#define AHO_CORASICK_H

#include <stddef.h>
#include <stdio.h>
#include <stdbool.h>

/// Search results are returned in the form of a
/// linked list of matches
struct match {
	size_t			start;
	size_t			len;
	unsigned char	type;

	struct match *			next;
	struct match *			prev;
};

typedef struct match match;


// Opaque AC trie structure
typedef struct ac ac;


/// Change the matching behavior
enum aho_corasick_options {
	AC_LEFTMOST		= 1 << 0,		//!< Prevent overlapping matches
	AC_LONGEST		= 1 << 1,		//!< Return only longest match, requires AC_LEFTMOST also
};



/// Create new search trie
ac * ac_new(int startingSize);


/// Free existing trie
void ac_free(ac * a);


/// Add search term to the trie
bool ac_insert(ac * a, const char * term, unsigned char type);


/// Prepare the trie for use
void ac_prepare(ac * a, int options);


/// Perform search - returned link list must be freed
match * ac_search(ac * a, int options, const unsigned char * source, size_t start, size_t len);


/// Monitor one character at a time for matches
size_t ac_step(size_t s, ac * a, int options, unsigned char c, size_t * len, unsigned char * type);


/// Free linked list of matches
void match_free(match * m);


/// Visualize the trie for debugging and analysis
void ac_to_graphviz(ac * a, FILE * out);


#endif
