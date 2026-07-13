#ifndef ZIP_LIBMULTIMARKDOWN7_H
#define ZIP_LIBMULTIMARKDOWN7_H

#include "miniz.h"
#include "text_buffer.h"

/// Create a new zip archive
mz_bool zip_new_archive(mz_zip_archive * pZip);
mz_bool zip_extract_to_path(mz_zip_archive * pZip, const char * path);
mz_bool zip_binary_extract_to_path(const char * data, size_t len, const char * path);

mz_bool zip_extract_file(mz_zip_archive * pZip, const char * fname, text_buffer * out);
mz_bool zip_binary_extract_file(const char * data, size_t len, const char * fname, text_buffer * out);

#endif
