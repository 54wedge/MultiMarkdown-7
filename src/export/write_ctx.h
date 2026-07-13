#ifndef WRITE_CTX_LIBMULTIMARKDOWN7_H
#define WRITE_CTX_LIBMULTIMARKDOWN7_H

#include <stdbool.h>
#include "libMultiMarkdown7.h"
#include "text_buffer.h"

/// Context information for parsing process
struct write_ctx {
	short			padding;
	short			skip_blocks;

	bool			in_recursive;
	bool			in_definition_list;
	bool			in_endnote;
	bool 			skip_endnote_label;
	bool 			in_figure;

	char			in_table_header;
	unsigned char	table_col_count;
	unsigned char	table_cell_count;
	char			table_alignment[255];

	char 	*		endnote_return;
	int				endnote_return_para_counter;

	uint16_t		random_footnote_seed;
	int				header_count;

	stack 	*		used_cite_stack;
	stack 	*		used_glos_stack;
	stack 	*		used_note_stack;

	stack *			inline_endnotes_to_free;
};

typedef struct write_ctx write_ctx;


write_ctx * write_ctx_new(void);
void write_ctx_free(write_ctx * c);

void pad(text_buffer * out, short n, write_ctx * c);

bool write_ctx_table_has_caption(mmd_node * t);
void write_ctx_get_table_alignments(write_ctx * c, mmd_node * table, const char * text);

#endif
