#ifndef libMultiMarkdown7_H
#define libMultiMarkdown7_H

#include <stdint.h>
#include <stdio.h>
#include "ast_node_type.h"


// Advance declarations
typedef struct mmd_node mmd_node;
typedef struct read_ctx read_ctx;
typedef struct stack stack;
typedef struct toc_node toc_node;

/// Return string containing MMD version
char * mmd_version(void);


/// Initialize random number generation and libcurl (if used)
void mmd_initialize(void);


/// Process MultiMarkdown text into another format
/// Output is sent to designated file stream (e.g. stdout)
/// search_path and source_path are used for file transclusion, can be nil to disable
void mmd_process_file(FILE * in, FILE * out, uint32_t options, const char * search_path, const char * source_path, char ** failed_path);
void mmd_process_filename(const char * fname, FILE * out, uint32_t options, const char * search_path, char ** failed_path);
void mmd_process_str(const char * text, FILE * out, uint32_t options, const char * search_path, const char * source_path, char ** failed_path);
void mmd_process_str_len(const char * text, size_t in_len, FILE * out, uint32_t options, const char * search_path, const char * source_path, char ** failed_path);
void mmd_process_url(const char * url, FILE * out, uint32_t options, const char * search_path, const char * source_path);


/// Returns text string (or binary data) -- will need to be freed
/// Length of output will be stored in out_len (especially needed for binary data formats)
char * mmd_process_file_to_str(FILE * in, size_t * out_len, uint32_t options, const char * search_path, const char * source_path, char ** failed_path);
char * mmd_process_filename_to_str(const char * fname, size_t * out_len, uint32_t options, const char * search_path, char ** failed_path);
char * mmd_process_str_to_str(const char * text, size_t * out_len, uint32_t options, const char * search_path, const char * source_path, char ** failed_path);
char * mmd_process_str_len_to_str(const char * text, size_t in_len, size_t * out_len, uint32_t options, const char * search_path, const char * source_path, char ** failed_path);
char * mmd_process_url_to_str(const char * url, size_t * out_len, uint32_t options, const char * search_path, const char * source_path);


/// Parse MultiMarkdown text into AST
/// Returns a tree of mmd_nodes that will need to be freed
/// read_ctx will be updated to contain structured information from the parse necessary
/// to create a full document (e.g. metadata, link definitions, etc.)
/// After parsing, you should not need to parse the original text again,
/// though you may have to grab certain character ranges
mmd_node * mmd_parse_file(FILE * in, read_ctx * c, uint32_t options);
mmd_node * mmd_parse_filename(const char * filename, read_ctx * c, uint32_t options);
mmd_node * mmd_parse_str(const char * text, read_ctx * c, uint32_t options);
mmd_node * mmd_parse_str_len(const char * text, size_t in_len, read_ctx * c, uint32_t options);


/// Process MultiMarkdown text into AST and output a description to
/// the specified file stream
void mmd_ast_file(FILE * in, FILE * out, uint32_t options);
void mmd_ast_filename(const char * fname, FILE * out, uint32_t options);
void mmd_ast_str(const char * text, FILE * out, uint32_t options);
void mmd_ast_str_len(const char * text, size_t in_len, FILE * out, uint32_t options);


/// Process MultiMarkdown text into AST with hash values and output a description to
/// the specified file stream
/// TODO: Add this to test suite for regression testing
void mmd_hash_file(FILE * in, FILE * out, uint32_t options);
void mmd_hash_filename(const char * fname, FILE * out, uint32_t options);
void mmd_hash_str(const char * text, FILE * out, uint32_t options);
void mmd_hash_str_len(const char * text, size_t in_len, FILE * out, uint32_t options);


/// Process MultiMarkdown text for metadata
/// read_ctx will need to be freed when finished
/// TODO: Make metadata extraction API simpler
read_ctx * mmd_metadata_filename(const char * fname, uint32_t options);
read_ctx * mmd_metadata_file(FILE * in, uint32_t options);
read_ctx * mmd_metadata_str(const char * text, uint32_t options);
read_ctx * mmd_metadata_str_len(const char * text, size_t in_len, uint32_t options);


/// Process MultiMarkdown text for tags
/// read_ctx will need to be freed when finished
read_ctx * mmd_tags_filename(const char * fname, uint32_t options);
read_ctx * mmd_tags_file(FILE * in, uint32_t options);
read_ctx * mmd_tags_str(const char * text, uint32_t options);
read_ctx * mmd_tags_str_len(const char * text, size_t in_len, uint32_t options);


/// Process MultiMarkdown text for TOC structure
toc_node * mmd_toc_filename(const char * fname, uint32_t options);
toc_node * mmd_toc_file(FILE * in, uint32_t options);
toc_node * mmd_toc_str(const char * text, uint32_t options);
toc_node * mmd_toc_str_len(const char * text, size_t in_len, uint32_t options);


/// Utility functions

void mmd_node_free(mmd_node * n);
void mmd_node_tree_free(mmd_node * n);

void toc_node_free(toc_node * n);
void toc_node_tree_free(toc_node * t);

/// These functions return a string that must be freed
char * criticmarkup_accepted(const char * text);
char * criticmarkup_rejected(const char * text);


/// Calculate hash values for AST (and return overall hash value)
uint32_t mmd_hash_node_tree(mmd_node * n);
/// Calculate hash value for individual node (and it's children)
uint32_t mmd_hash_node(mmd_node * n);

/// Print node tree hash values to designated file stream
void mmd_node_tree_describe_hash(mmd_node * n, FILE * out);

/// read_ctx management
read_ctx * read_ctx_new(uint32_t options);
void read_ctx_reset(read_ctx * c, uint32_t options);
void read_ctx_free(read_ctx * c);

void custom_seed_rand(void);


enum output_format {
	FORMAT_HTML,								//!< Plain HTML
	FORMAT_AST,									//!< Display the AST for informational/debugging purposes
	FORMAT_EPUB,								//!< EPUB v3
	FORMAT_HASH,								//!< Display the AST with hash values for informational/debugging purposes
	FORMAT_ITMZ,								//!< iThoughts Mind Mapping document
	FORMAT_LATEX,								//!< LaTeX to generate PDF
	FORMAT_BEAMER,								//!< Beamer (slide presentations in LaTeX)
	FORMAT_LTX_TALK,							//!< ltx-talk (modern slide presentations in LaTeX)
	FORMAT_MMD,									//!< Raw MultiMarkdown source text
	FORMAT_OPML,								//!< Outline Processor Markup Language for outliners or mind-mapping programs
	FORMAT_TEXTBUNDLE,							//!< TextBundle is a package file format for macOS/iOS
	FORMAT_TEXTPACK,							//!< Compressed variant of the TextBundle file format

	FORMAT_DOCX,
	FORMAT_FODT,
	FORMAT_ODT,
};


enum smart_quote_language {
	QUOTES_ENGLISH,								//!< English smart quotes
	QUOTES_DUTCH,								//!< Dutch smart quotes
	QUOTES_FRENCH,								//!< French smart quotes
	QUOTES_GERMAN,								//!< German smart quotes
	QUOTES_GERMAN_GUILLEMETS,					//!< German guillemets smart quotes
	QUOTES_SPANISH,								//!< Spanish smart quotes
	QUOTES_SWEDISH,								//!< Swedish smart quotes
};


enum language {
	LANGUAGE_EN,								//!< English language markup
	LANGUAGE_ES,								//!< Spanish language markup
	LANGUAGE_DE,								//!< German language markup
	LANGUAGE_FR,								//!< French language markup
	LANGUAGE_NL,								//!< Dutch language markup
	LANGUAGE_SV,								//!< Swedish language markup
	LANGUAGE_HE,								//!< Hebrew language markup
};


enum mmd_options {
	// First 5 bits are for output_format (32 max)
	// Next 4 bits are for smart_quote_language (16 max)
	// Next 4 bits are for language (16 max)
	MMD_OPTION_TRANSCLUDE		= 1 << 13,		//!< Enable file transclusion
	MMD_OPTION_STATS			= 1 << 14,		//!< Display performance stats on stderr
	MMD_OPTION_BLOCKS_ONLY		= 1 << 15,		//!< Process block-level tokens only; do not parse inside the blocks
	MMD_OPTION_MMD_HEADER		= 1 << 16,		//!< Enable use of `mmd header` and `mmd footer` metadata
	MMD_OPTION_RANDOM_NOTE_ID	= 1 << 17,		//!< Use random footnote id # to avoid collisions
	MMD_OPTION_RANDOM_HEADER_ID	= 1 << 18,		//!< Use random header id # to avoid collisions
	MMD_OPTION_COMPATIBILITY	= 1 << 19,		//!< Limit functionality to core Markdown features
	MMD_OPTION_CRITIC_ACCEPT	= 1 << 20,		//!< Accept all proposed changes
	MMD_OPTION_CRITIC_REJECT	= 1 << 21,		//!< Reject all proposed changes
	MMD_OPTION_COMPLETE			= 1 << 22,		//!< Force creation of complete document
	MMD_OPTION_SNIPPET			= 1 << 23,		//!< Force creation of snippet instead of complete document
	MMD_OPTION_EMBED_ASSETS		= 1 << 24,		//!< Embed assets (images, CSS) within the output file itself (eg. HTML)
	MMD_OPTION_STORE_ASSETS		= 1 << 25,		//!< Store assets (images, CSS) within archive file formats
	MMD_OPTION_DOWNLOAD_ASSETS	= 1 << 26,		//!< Attempt to download assets from the internet for storage
	MMD_OPTION_PARSE_HTML		= 1 << 27,		//!< Convert from HTML to MMD text before parsing
	MMD_OPTION_PARSE_OPML		= 1 << 28,		//!< Convert from OPML to MMD text before parsing
	MMD_OPTION_PARSE_ITMZ		= 1 << 29,		//!< Convert from ITMZ to MMD text before parsing
};


/// Macros to extract specific options
#define MMD_OUT_FORMAT_MASK 0x1f
#define MMD_SMART_QUOTE_MASK 0x01e0
#define MMD_LANGUAGE_MASK 0x1E00

/// Extract Output format from options
#define MMD_OUT_FORMAT_FROM_OPTS(x) ((x & MMD_OUT_FORMAT_MASK) >> 0)

/// Extract Smart Quotes language from options
#define MMD_SMART_QUOTE_FROM_OPTS(x) ((x & MMD_SMART_QUOTE_MASK) >> 5)

/// Extract markup language from options
#define MMD_LANGUAGE_FROM_OPTS(x) ((x & MMD_LANGUAGE_MASK) >> 9)


/// Nodes are used to build the AST during parsing
struct mmd_node {
	unsigned char		type;		//!< type for this node
	uint32_t			hash;		//!< hash for the node, useful when comparing two parse trees for similar branches

	size_t				start;		//!< Starting offset (in bytes) in the source text for this node
	size_t				len;		//!< Byte length in the source text for this node

	struct mmd_node *	next;		//!< Pointer to next node in the AST
	struct mmd_node *	child;		//!< Pointer to first child node in the AST
	struct mmd_node *	tail;		//!< Pointer to last sibling node in the AST

	struct mmd_node *	content;	//!< If node was parsed into span-level content, place it here
};


/// Line nodes are used specifically for parsing individual lines of text into the block structure
struct mmd_line_node {
	mmd_node			general;	//!< mmd_line_node starts with regular mmd_node

	size_t				c_start;	//!< Starting offset (in bytes) for line content (excluding line level markup)
	size_t				c_len;		//!< Byte length for content of the line (excluding line level markup)
};

typedef struct mmd_line_node mmd_line_node;


/// TOC nodes are used for extracting structure from the document
struct toc_node {
	char *				title;
	char *				label;

	size_t				start;
	size_t				end;

	struct toc_node *	next;
	struct toc_node *	child;
};


/// Macros to determine node class based on type value
#define MMD_TYPE_MASK 0xc0
#define MMD_TOKEN_MASK 0x80

#define MMD_NODE_IS_LINE(x)		((((mmd_node*)x)->type & MMD_TYPE_MASK) == 0x00)
#define MMD_NODE_IS_BLOCK(x)	((((mmd_node*)x)->type & MMD_TYPE_MASK) == 0x40)
#define MMD_NODE_IS_TOKEN(x)	((((mmd_node*)x)->type & MMD_TOKEN_MASK) == 0x80)

void read_ctx_dump_headers(read_ctx * c);

#endif
