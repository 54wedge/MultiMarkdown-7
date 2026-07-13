#ifndef TOC_NODE_LIBMULTIMARKDOWN7_H
#define TOC_NODE_LIBMULTIMARKDOWN7_H

#include "libMultiMarkdown7.h"
#include "text_buffer.h"

toc_node * mmd_toc_buffer(text_buffer * buffer, uint32_t options);

toc_node * read_ctx_get_toc(read_ctx * c, const char * text, size_t len);

#endif
