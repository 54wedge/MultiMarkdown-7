#ifndef MMD_SCANNER_LIBMULTIMARKDOWN7_H
#define MMD_SCANNER_LIBMULTIMARKDOWN7_H

#include <stddef.h>

/// Re2c scanner data -- this structure is used by the re2c
/// scanner to track progress and offsets within the source
/// string.
struct Scanner {
	const char *	text;		//!< Start of text to be scanned
	const char *	stop;		//!< End of text to be scanned
	const char *	start;		//!< Start of current token
	const char *	cur;		//!< Character currently being matched
	const char *	ptr;		//!< Used for backtracking by re2c
	const char *	ctx;
	unsigned char	curType;	//!< Type of current token
	int				depth;

	int				allow_meta;	//!< Is metadata allowed here?

	const char *	c_start;
	const char *	c_end;
};

typedef struct Scanner Scanner;


// Basic scanner struct

#define YYCTYPE		unsigned char
#define YYCURSOR	s->cur
#define YYMARKER	s->ptr
#define YYCTXMARKER	s->ctx
#define YYLIMIT		s->stop
#define YYDEBUG(state, symbol) fprintf(stdout, "%d => %c\n", state, symbol)


/// Build a scanner for a given text
Scanner mmd_scanner(const char * text, size_t len);

#endif
