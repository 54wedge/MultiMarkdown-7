#ifndef MMD_TOKENIZER_LIBMULTIMARKDOWN7_H
#define MMD_TOKENIZER_LIBMULTIMARKDOWN7_H

#include "libMultiMarkdown7.h"
#include "mmd_node_pool.h"

typedef struct mmd_tokenizer mmd_tokenizer;

/// Create new tokenizer for a given block
mmd_tokenizer * mmd_tokenizer_new(const char * text, mmd_node * block, read_ctx * c, mmd_node_pool * p, uint32_t options);

void mmd_tokenizer_free(mmd_tokenizer * z);

/// Type for next token from tokenizer
unsigned char mmd_tokenizer_node_type(mmd_tokenizer * z);


/// Get current token and scan the next
mmd_node * mmd_tokenizer_accept_token(mmd_tokenizer * z, mmd_node_pool * p, uint32_t options);


#endif
