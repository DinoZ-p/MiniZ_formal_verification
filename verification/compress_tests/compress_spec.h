// Compression/decompression function specifications

#ifndef COMPRESS_SPEC_H
#define COMPRESS_SPEC_H

#include "../../miniz.h"

#define COMPRESS_PRE(pDest, pDest_len, pSource, source_len) \
    (pDest != NULL && \
     pDest_len != NULL && \
     pSource != NULL && \
     __CPROVER_r_ok(pSource, source_len) && \
     source_len <= SIZE_MAX && \
     *pDest_len >= mz_compressBound(source_len))

#define COMPRESS_POST(status, compressed_len, source_len) \
    ((status == MZ_OK) ==> \
     (compressed_len > 0 && \
      compressed_len <= mz_compressBound(source_len)))

#define UNCOMPRESS_PRE(pDest, pDest_len, pSource, source_len) \
    (pDest != NULL && \
     pDest_len != NULL && \
     pSource != NULL && \
     __CPROVER_r_ok(pSource, source_len) && \
     source_len <= SIZE_MAX && \
     *pDest_len >= source_len)

#define UNCOMPRESS_POST(status, decompressed_len, original_len) \
    ((status == MZ_OK) ==> (decompressed_len == original_len))

#define COMPRESS2_PRE(pDest, pDest_len, pSource, source_len, level) \
    (pDest != NULL && \
     pDest_len != NULL && \
     pSource != NULL && \
     __CPROVER_r_ok(pSource, source_len) && \
     source_len <= SIZE_MAX && \
     *pDest_len >= mz_compressBound(source_len) && \
     (level == MZ_DEFAULT_COMPRESSION || (level >= 0 && level <= 10)))

#define COMPRESS2_POST(status, compressed_len, source_len) \
    ((status == MZ_OK) ==> \
     (compressed_len > 0 && \
      compressed_len <= mz_compressBound(source_len)))

#define COMPRESS2_LEVEL_CONSISTENCY(status1, status2, level1, level2) \
    (((level1 >= 0 && level1 <= 10) && (level2 >= 0 && level2 <= 10)) ==> \
     ((status1 == MZ_OK) == (status2 == MZ_OK)))

#define COMPRESS2_LEVEL_VALID(level) \
    (level >= 0 && level <= 10)

#endif
