#ifndef MMD_PARSER_HAND_2_LIBMULTIMARKDOWN7_H
#define MMD_PARSER_HAND_2_LIBMULTIMARKDOWN7_H

#include "libMultiMarkdown7.h"
#include "mmd_node_pool.h"
#include "vector_line_node.h"

/// Given source text, return a tree of the line structure
mmd_line_node * mmd_scan_lines(const char * text, size_t len, uint32_t options);


/// Given source text, parse it into AST
mmd_node * mmd_parse_text(const char * text, size_t len, vector_line_node * vl, mmd_node_pool * vn, read_ctx * r, uint32_t options);

/// Parse source text, but only for metadata
mmd_node * mmd_parse_metadata(const char * text, size_t len, vector_line_node * vl, mmd_node_pool * p, read_ctx * r, uint32_t options);

#endif
