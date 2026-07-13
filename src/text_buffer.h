#ifndef TEXT_BUFFER_LIBMULTIMARKDOWN7_H
#define TEXT_BUFFER_LIBMULTIMARKDOWN7_H

#include <stddef.h>
#include <stdio.h>

typedef struct {
	char 	*	text;
	size_t		len;
	size_t		capacity;
	int			padding;
} text_buffer;


text_buffer * text_buffer_new(size_t capacity);

void text_buffer_free(text_buffer * b, int free_text);

/// Append array of characters
void text_buffer_append_text(text_buffer * b, const char * text, size_t len);

/// Append single character
void text_buffer_append_c(text_buffer * b, char c);

/// Append a formatted string (this will not be as fast)
void text_buffer_append_printf(text_buffer * b, const char * format, ...);

/// Replace a section of existing string with new string
void text_buffer_replace_range(text_buffer * b, size_t pos, size_t len, const char * replacement, size_t replacement_len);

/// Insert new string into existing string
void text_buffer_insert_text(text_buffer * b, size_t pos, const char * text, size_t text_len);

/// Insert new string prior to existing string
void text_buffer_prepend_text(text_buffer * b, const char * text, size_t text_len);

/// Read from file stream into a buffer
text_buffer * buffer_file(FILE * in, size_t capacity);
text_buffer * buffer_filename(const char * fname, size_t capacity);
void text_buffer_delete_range(text_buffer * b, size_t pos, size_t len);
void text_buffer_delete_bom(text_buffer * b);

/// Pad text with newlines
void text_buffer_pad(text_buffer * b, short n);

/// Remove trailing whitespace
void text_buffer_trim_trailing_whitespace(text_buffer * b);

/// Convert trailing CRLF to LF
void text_buffer_fix_trailing_newline(text_buffer * b);

/// Remove trailing CR or LF
void text_buffer_trim_trailing_newline(text_buffer * b);

/// Replace occurences of target with replacement
void text_buffer_replace_string(text_buffer * b, const char * target, const char * replacement);

#endif
