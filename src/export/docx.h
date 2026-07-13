#ifndef DOCX_LIBMULTIMARKDOWN7_H
#define DOCX_LIBMULTIMARKDOWN7_H

void export_docx(mmd_node * b, const char * text, text_buffer * out, read_ctx * r, uint32_t options, const char * source_path);

#endif
