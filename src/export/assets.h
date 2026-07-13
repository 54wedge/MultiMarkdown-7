#ifndef ASSETS_LIBMULTIMARKDOWN7_H
#define ASSETS_LIBMULTIMARKDOWN7_H

#include "read_ctx.h"
#include "zip.h"

/// Add assets to zip archive
mz_bool archive_asset_from_file(mz_zip_archive * pZip, const char * destination, const char * fname, const char * directory);
mz_bool archive_assets_to_zip(mz_zip_archive * pZip, read_ctx * r, const char * destination, const char * directory, uint32_t options);


/// Store asset data
void asset_store_data(asset * a, uint32_t options, const char * source_path, read_ctx * r);

#endif
