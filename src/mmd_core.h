#ifndef MMD_CORE_libMultiMarkdown7_H
#define MMD_CORE_libMultiMarkdown7_H

#include "libMultiMarkdown7.h"
#include "text_buffer.h"

void mmd_process_buffer(text_buffer * source_buffer, text_buffer * out_buffer, uint32_t options, const char * search_path, const char * source_path, char ** failed_path);
char * mmd_process_buffer_to_str(text_buffer * source_buffer, size_t * out_len, uint32_t options, const char * search_path, const char * source_path, char ** failed_path);
mmd_node * mmd_parse_buffer(text_buffer * buffer, read_ctx * c, uint32_t options);
void mmd_ast_buffer(text_buffer * buffer, FILE *out, uint32_t options);
void mmd_hash_buffer(text_buffer * buffer, FILE *out, uint32_t options);
read_ctx * mmd_metadata_buffer(text_buffer * buffer, uint32_t options);
read_ctx * mmd_tags_buffer(text_buffer * buffer, uint32_t options);


#endif
