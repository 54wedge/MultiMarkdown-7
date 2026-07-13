#ifndef MMD_LINE_SCANNER_libMultiMarkdown7_H
#define MMD_LINE_SCANNER_libMultiMarkdown7_H

#include "libMultiMarkdown7.h"
#include "mmd_node_pool.h"
#include "mmd_scanner.h"

/// Scan text for MultiMarkdown line types
int mmd_line_scan(Scanner * s, uint32_t options);


/// Convert to loose list if appropriate
void flag_list_loose(mmd_node * n);

void extract_trailing_empty_lines(mmd_node_pool * p, mmd_node *n);

#endif
