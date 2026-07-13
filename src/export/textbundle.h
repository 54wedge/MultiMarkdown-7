#ifndef TEXTBUNDLE_LIBMULTIMARKDOWN7_H
#define TEXTBUNDLE_LIBMULTIMARKDOWN7_H

#include "libMultiMarkdown7.h"
#include "text_buffer.h"

void export_textbundle(mmd_node * b, text_buffer * source, text_buffer * out, read_ctx * r, uint32_t options, const char * source_path);

#endif
