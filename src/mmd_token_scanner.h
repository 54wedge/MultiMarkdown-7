#ifndef MMD_TOKEN_SCANNER_LIBMULTIMARKDOWN7_H
#define MMD_TOKEN_SCANNER_LIBMULTIMARKDOWN7_H

#include "mmd_scanner.h"
#include <stddef.h>
#include <stdint.h>
#include "read_ctx.h"


enum table_alignment {
	ALIGN_LEFT		= 1 << 0,
	ALIGN_RIGHT		= 1 << 1,
	ALIGN_CENTER	= 1 << 2,
	ALIGN_WRAP		= 1 << 3,
};


/// Scan text for MultiMarkdown tokens
int mmd_token_scan(Scanner * s, uint32_t options);

/// Scan text for CriticMarkup tokens
int criticmarkup_token_scan(Scanner * s);

abbr_def * scan_ref_abbr(const char * text, size_t len);
link_def * scan_ref_link(const char * text, size_t len);
attr * scan_link_attributes(const char * text, size_t len, size_t * scanned);
endnote_def * scan_ref_endnote(const char * text, size_t len);

int scan_table_alignment(const char * text);

size_t scan_html(const char * text);
size_t scan_url(const char * text);
size_t scan_email(const char * text);

size_t scan_metadata(const char * text, size_t len, meta ** m);

char * copy_fence_language_specificer(const char * text);
void scan_toc_range(const char * text, int * min, int * max);

size_t is_valid_ref_link(const char * text, size_t len);

#endif
