#ifndef OUTLINE_IMPORT_LIBMULTIMARKDOWN7_H
#define OUTLINE_IMPORT_LIBMULTIMARKDOWN7_H

#include "text_buffer.h"

enum outline_type {
	OUTLINE_OPML,
	OUTLINE_ITMZ,
};


/// If the source text is ITMZ, convert to MultiMarkdown text and replace the buffer
int mmd_import_outline(text_buffer * source_buffer, enum outline_type type);


#endif
