#ifndef LATEX_LIBMULTIMARKDOWN7_H
#define LATEX_LIBMULTIMARKDOWN7_H

#include "libMultiMarkdown7.h"
#include "text_buffer.h"

void export_latex(mmd_node * b, const char * text, text_buffer * out, read_ctx * r, uint32_t options, enum output_format format);

#endif
