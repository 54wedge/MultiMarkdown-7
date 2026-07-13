#ifndef OUTLINE_LIBMULTIMARKDOWN7_H
#define OUTLINE_LIBMULTIMARKDOWN7_H

#include "libMultiMarkdown7.h"
#include "text_buffer.h"

void export_outline(mmd_node * b, const char * text, size_t len, text_buffer * out, read_ctx * r, uint32_t options, enum output_format format);

#endif
