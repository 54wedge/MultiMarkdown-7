#ifndef DC_LIBMULTIMARKDOWN7_H
#define DC_LIBMULTIMARKDOWN7_H

#include "libMultiMarkdown7.h"
#include "text_buffer.h"

enum dc_metadata {
	DC_CREATOR,
	DC_IDENTIFIER,
	DC_LANGUAGE,
	DC_TITLE,
	DC_PUBLISHER,
	DC_DATE,
};


void dc_write_term(text_buffer * out, enum dc_metadata term, const char * value, const char * id, const char * lead);

void dc_write_language(text_buffer * out, enum language lang);

#endif
