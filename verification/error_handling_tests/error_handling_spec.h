// Error handling path specification

#ifndef ERROR_HANDLING_SPEC_H
#define ERROR_HANDLING_SPEC_H

#include "../../miniz.h"
#include <limits.h>

// Insufficient buffer preconditions/postconditions
#define INSUFFICIENT_BUFFER_PRE(pDest_len, required_len) \
    (*pDest_len < required_len)

#define INSUFFICIENT_BUFFER_POST(status) \
    ((status == MZ_BUF_ERROR) || (status == MZ_PARAM_ERROR))

// NULL pointer preconditions/postconditions
#define NULL_POINTER_PRE(ptr) \
    (ptr == NULL)

#define NULL_POINTER_POST(status) \
    (status == MZ_PARAM_ERROR)

// Invalid input data preconditions/postconditions
#define INVALID_DATA_PRE(pSource, source_len) \
    (pSource != NULL && source_len > 0)

#define INVALID_DATA_POST(status) \
    ((status == MZ_DATA_ERROR) || (status == MZ_STREAM_ERROR))

// Boundary conditions
#define ZERO_BYTE_PRE(source_len) \
    (source_len == 0)

#define MAX_SIZE_PRE(source_len) \
    (source_len == SIZE_MAX || source_len > SIZE_MAX / 2)

#define BOUNDARY_POST(status) \
    ((status == MZ_OK) || \
     (status == MZ_PARAM_ERROR) || \
     (status == MZ_BUF_ERROR) || \
     (status == MZ_MEM_ERROR))

// Invalid compression level preconditions/postconditions
#define INVALID_LEVEL_PRE(level) \
    (level < -1 || level > 10)

#define INVALID_LEVEL_POST(status) \
    (status == MZ_PARAM_ERROR)

// General error status validation
#define ERROR_STATUS_VALID(status) \
    ((status == MZ_OK) || \
     (status == MZ_STREAM_END) || \
     (status == MZ_NEED_DICT) || \
     (status == MZ_ERRNO) || \
     (status == MZ_STREAM_ERROR) || \
     (status == MZ_DATA_ERROR) || \
     (status == MZ_MEM_ERROR) || \
     (status == MZ_BUF_ERROR) || \
     (status == MZ_VERSION_ERROR) || \
     (status == MZ_PARAM_ERROR))

#endif
