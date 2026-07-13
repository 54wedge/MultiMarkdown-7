#ifndef AST_LIBMULTIMARKDOWN7_H
#define AST_LIBMULTIMARKDOWN7_H

void export_ast(mmd_node * b, const char * text, text_buffer * out);
void export_hash(mmd_node * b, text_buffer * out);

#endif
