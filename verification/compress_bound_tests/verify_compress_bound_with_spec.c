// mz_compressBound verification with preconditions/postconditions

#ifndef MINIZ_EXPORT
#define MINIZ_EXPORT
#endif

#include "../../miniz.h"
#include "compress_bound_spec.h"
#include <assert.h>
#include <limits.h>

mz_ulong mz_compressBound_verified(mz_ulong source_len)
{
    __CPROVER_assume(COMPRESS_BOUND_PRE(source_len));
    mz_ulong result = mz_compressBound(source_len);
    assert(COMPRESS_BOUND_POST(result, source_len));
    return result;
}

int main() {
    mz_ulong len1, len2;
    mz_ulong bound1, bound2;
    
    __CPROVER_assume(len1 >= 0 && len1 <= 1000);
    __CPROVER_assume(len2 >= 0 && len2 <= 1000);
    
    bound1 = mz_compressBound_verified(len1);
    assert(bound1 >= len1);
    
    mz_ulong bound_zero = mz_compressBound_verified(0);
    assert(bound_zero >= 0);
    
    if (len1 < len2) {
        bound1 = mz_compressBound_verified(len1);
        bound2 = mz_compressBound_verified(len2);
        assert(bound1 < bound2);
    }
    
    bound1 = mz_compressBound_verified(len1);
    bound2 = mz_compressBound_verified(len1);
    assert(bound1 == bound2);
    
    mz_ulong bound_small = mz_compressBound_verified(1);
    assert(bound_small >= 1);
    
    mz_ulong bound_medium = mz_compressBound_verified(100);
    assert(bound_medium >= 100);
    
    return 0;
}
