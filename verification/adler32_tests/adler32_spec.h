// mz_adler32 function specification

#ifndef ADLER32_SPEC_H
#define ADLER32_SPEC_H

#include "../../miniz.h"

#define ADLER32_PRE(ptr, buf_len) \
    ((ptr == NULL) || \
     (__CPROVER_r_ok(ptr, buf_len) && buf_len <= SIZE_MAX))

#define ADLER32_POST(result) \
    (result >= MZ_ADLER32_INIT && \
     result <= 0xFFFFFFFFUL)

#endif
