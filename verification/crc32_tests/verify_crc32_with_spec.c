// mz_crc32 verification with preconditions/postconditions

#ifndef MINIZ_EXPORT
#define MINIZ_EXPORT
#endif

#include "../../miniz.h"
#include "crc32_spec.h"
#include <assert.h>

mz_ulong mz_crc32_verified(mz_ulong crc, const unsigned char *ptr, size_t buf_len)
{
    __CPROVER_assume(CRC32_PRE(ptr, buf_len));
    mz_ulong result = mz_crc32(crc, ptr, buf_len);
    assert(CRC32_POST(result));
    return result;
}

int main() {
    unsigned char data[20];
    size_t len;
    __CPROVER_assume(len > 0 && len <= 20);
    
    mz_ulong result = mz_crc32_verified(MZ_CRC32_INIT, data, len);
    assert(CRC32_POST(result));
    
    mz_ulong result2 = mz_crc32_verified(MZ_CRC32_INIT, data, len);
    assert(result == result2);
    
    mz_ulong result_empty = mz_crc32_verified(MZ_CRC32_INIT, NULL, 0);
    assert(result_empty == MZ_CRC32_INIT);
    assert(CRC32_POST(result_empty));
    
    return 0;
}
