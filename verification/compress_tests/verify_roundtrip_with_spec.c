// Compression/decompression roundtrip verification

#ifndef MINIZ_EXPORT
#define MINIZ_EXPORT
#endif

#include "../../miniz.h"
#include "compress_spec.h"
#include <assert.h>
#include <string.h>

#define MAX_SIZE 64

int mz_compress_verified(unsigned char *pDest, mz_ulong *pDest_len,
                        const unsigned char *pSource, mz_ulong source_len)
{
    __CPROVER_assume(COMPRESS_PRE(pDest, pDest_len, pSource, source_len));
    int status = mz_compress(pDest, pDest_len, pSource, source_len);
    assert(COMPRESS_POST(status, *pDest_len, source_len));
    return status;
}

int mz_uncompress_verified(unsigned char *pDest, mz_ulong *pDest_len,
                           const unsigned char *pSource, mz_ulong source_len)
{
    __CPROVER_assume(UNCOMPRESS_PRE(pDest, pDest_len, pSource, source_len));
    int status = mz_uncompress(pDest, pDest_len, pSource, source_len);
    assert(UNCOMPRESS_POST(status, *pDest_len, source_len));
    return status;
}

int main() {
    unsigned char input[MAX_SIZE];
    unsigned char compressed[MAX_SIZE * 2];
    unsigned char decompressed[MAX_SIZE];
    mz_ulong compressed_len = MAX_SIZE * 2;
    mz_ulong decompressed_len = MAX_SIZE;
    unsigned int input_len = 8;
    
    int status = mz_compress_verified(compressed, &compressed_len, input, input_len);
    assert(status == MZ_OK);
    
    decompressed_len = MAX_SIZE;
    status = mz_uncompress_verified(decompressed, &decompressed_len, compressed, compressed_len);
    assert(status == MZ_OK);
    
    assert(decompressed_len == input_len);
    assert(memcmp(input, decompressed, input_len) == 0);
    
    return 0;
}
