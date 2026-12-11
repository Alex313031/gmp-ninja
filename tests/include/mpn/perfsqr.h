/* Upstream generates mpn/perfsqr.h in the build tree and two tests include
   it by that path.  Here the pregenerated copies live in missing/x86
   (32-bit limbs) and missing/x64 (64-bit limbs). */
#if defined(__x86_64__) || defined(_M_X64)
#include "../../../missing/x64/perfsqr.h"
#else
#include "../../../missing/x86/perfsqr.h"
#endif
