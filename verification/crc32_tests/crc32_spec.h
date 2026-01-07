// mz_crc32 function specification

#ifndef CRC32_SPEC_H
#define CRC32_SPEC_H

#include "../../miniz.h"

#define CRC32_PRE(ptr, buf_len) \
    ((ptr == NULL) || \
     (__CPROVER_r_ok(ptr, buf_len) && buf_len <= SIZE_MAX))

#define CRC32_POST(result) \
    (result >= 0x00000000UL && \
     result <= 0xFFFFFFFFUL)

#endif
