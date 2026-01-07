// mz_compress2 verification with compression levels

#ifndef MINIZ_EXPORT
#define MINIZ_EXPORT
#endif

#include "../../miniz.h"
#include "compress_spec.h"
#include <assert.h>
#include <string.h>

#define MAX_SIZE 32

int mz_compress2_verified(unsigned char *pDest, mz_ulong *pDest_len,
                          const unsigned char *pSource, mz_ulong source_len,
                          int level)
{
    __CPROVER_assume(COMPRESS2_PRE(pDest, pDest_len, pSource, source_len, level));
    int status = mz_compress2(pDest, pDest_len, pSource, source_len, level);
    assert(COMPRESS2_POST(status, *pDest_len, source_len));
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
    unsigned char compressed1[MAX_SIZE * 2];
    unsigned char compressed2[MAX_SIZE * 2];
    unsigned char decompressed1[MAX_SIZE];
    unsigned char decompressed2[MAX_SIZE];
    mz_ulong compressed_len1 = MAX_SIZE * 2;
    mz_ulong compressed_len2 = MAX_SIZE * 2;
    mz_ulong decompressed_len1 = MAX_SIZE;
    mz_ulong decompressed_len2 = MAX_SIZE;
    unsigned int input_len = 8;
    int level1, level2;
    
    __CPROVER_assume(level1 >= 0 && level1 <= 10);
    __CPROVER_assume(level2 >= 0 && level2 <= 10);
    
    int status1 = mz_compress2_verified(compressed1, &compressed_len1, input, input_len, level1);
    int status2 = mz_compress2_verified(compressed2, &compressed_len2, input, input_len, level2);
    
    if (COMPRESS2_LEVEL_VALID(level1) && COMPRESS2_LEVEL_VALID(level2)) {
        assert(status1 == MZ_OK);
        assert(status2 == MZ_OK);
        assert(COMPRESS2_LEVEL_CONSISTENCY(status1, status2, level1, level2));
        
        decompressed_len1 = MAX_SIZE;
        int uncompress_status1 = mz_uncompress_verified(decompressed1, &decompressed_len1,
                                                        compressed1, compressed_len1);
        assert(uncompress_status1 == MZ_OK);
        assert(decompressed_len1 == input_len);
        assert(memcmp(input, decompressed1, input_len) == 0);
        
        decompressed_len2 = MAX_SIZE;
        int uncompress_status2 = mz_uncompress_verified(decompressed2, &decompressed_len2,
                                                        compressed2, compressed_len2);
        assert(uncompress_status2 == MZ_OK);
        assert(decompressed_len2 == input_len);
        assert(memcmp(input, decompressed2, input_len) == 0);
    }
    
    if (level1 < level2 && COMPRESS2_LEVEL_VALID(level1) && COMPRESS2_LEVEL_VALID(level2)) {
        assert(compressed_len1 > 0 && compressed_len1 <= mz_compressBound(input_len));
        assert(compressed_len2 > 0 && compressed_len2 <= mz_compressBound(input_len));
    }
    
    unsigned char compressed_speed[MAX_SIZE * 2];
    unsigned char compressed_best[MAX_SIZE * 2];
    mz_ulong compressed_len_speed = MAX_SIZE * 2;
    mz_ulong compressed_len_best = MAX_SIZE * 2;
    
    int status_speed = mz_compress2_verified(compressed_speed, &compressed_len_speed,
                                             input, input_len, MZ_BEST_SPEED);
    int status_best = mz_compress2_verified(compressed_best, &compressed_len_best,
                                            input, input_len, MZ_BEST_COMPRESSION);
    
    assert(status_speed == MZ_OK);
    assert(status_best == MZ_OK);
    
    unsigned char decompressed_speed[MAX_SIZE];
    unsigned char decompressed_best[MAX_SIZE];
    mz_ulong decompressed_len_speed = MAX_SIZE;
    mz_ulong decompressed_len_best = MAX_SIZE;
    
    int uncompress_status_speed = mz_uncompress_verified(decompressed_speed, &decompressed_len_speed,
                                                         compressed_speed, compressed_len_speed);
    assert(uncompress_status_speed == MZ_OK);
    assert(decompressed_len_speed == input_len);
    assert(memcmp(input, decompressed_speed, input_len) == 0);
    
    int uncompress_status_best = mz_uncompress_verified(decompressed_best, &decompressed_len_best,
                                                        compressed_best, compressed_len_best);
    assert(uncompress_status_best == MZ_OK);
    assert(decompressed_len_best == input_len);
    assert(memcmp(input, decompressed_best, input_len) == 0);
    
    unsigned char compressed_default[MAX_SIZE * 2];
    mz_ulong compressed_len_default = MAX_SIZE * 2;
    int status_default = mz_compress2_verified(compressed_default, &compressed_len_default,
                                               input, input_len, MZ_DEFAULT_COMPRESSION);
    assert(status_default == MZ_OK);
    
    unsigned char decompressed_default[MAX_SIZE];
    mz_ulong decompressed_len_default = MAX_SIZE;
    int uncompress_status_default = mz_uncompress_verified(decompressed_default, &decompressed_len_default,
                                                           compressed_default, compressed_len_default);
    assert(uncompress_status_default == MZ_OK);
    assert(decompressed_len_default == input_len);
    assert(memcmp(input, decompressed_default, input_len) == 0);
    
    return 0;
}
