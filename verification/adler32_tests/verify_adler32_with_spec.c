// mz_adler32 verification with preconditions/postconditions

#ifndef MINIZ_EXPORT
#define MINIZ_EXPORT
#endif

#include "../../miniz.h"
#include "adler32_spec.h"
#include <assert.h>

mz_ulong mz_adler32_verified(mz_ulong adler, const unsigned char *ptr, size_t buf_len)
{
    __CPROVER_assume(ADLER32_PRE(ptr, buf_len));
    mz_ulong result = mz_adler32(adler, ptr, buf_len);
    assert(ADLER32_POST(result));
    return result;
}

int main() {
    unsigned char data[20];
    size_t len;
    __CPROVER_assume(len > 0 && len <= 20);
    
    mz_ulong result = mz_adler32_verified(MZ_ADLER32_INIT, data, len);
    assert(ADLER32_POST(result));
    
    mz_ulong result2 = mz_adler32_verified(MZ_ADLER32_INIT, data, len);
    assert(result == result2);
    
    return 0;
}
