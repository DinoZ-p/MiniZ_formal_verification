// mz_compressBound function specification

#ifndef COMPRESS_BOUND_SPEC_H
#define COMPRESS_BOUND_SPEC_H

#include "../../miniz.h"

#define COMPRESS_BOUND_PRE(source_len) \
    (source_len <= SIZE_MAX)

#define COMPRESS_BOUND_POST(result, source_len) \
    (result >= source_len && \
     result <= SIZE_MAX)

#define COMPRESS_BOUND_MONOTONIC(len1, len2, bound1, bound2) \
    ((len1 < len2) ==> (bound1 < bound2))

#endif
