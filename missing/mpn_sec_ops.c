/* mpn_sec_ops.c -- expand the multi-function generic mpn sources.

   Several .c files in mpn/generic produce a different function depending
   on which OPERATION_* macro is defined when they're compiled.  Autotools
   handles this by compiling the same .c file multiple times with different
   -D flags; GN's source_set model gives every translation unit a unique
   object name, so we instead include each source once per OPERATION here.

   When the asm pipeline is on, some of these functions come from
   libgmp_asm.a instead (which ones depends on the CPU tune, e.g. the
   Pentium and x86_64 tunes have asm popcount/hamdist and logops).  The
   build then defines GMP_ASM_HAVE_<function> for each of them (see
   gmp_asm_have_defines in asm.gni) so the C copy is left out here and the
   link doesn't get duplicate symbols.
*/

#ifndef GMP_ASM_HAVE_sec_add_1
#define OPERATION_sec_add_1 1
#include "mpn/generic/sec_aors_1.c"
#undef FNAME
#undef FNAME_itch
#undef OP_N
#undef OPERATION_sec_add_1
#endif

#ifndef GMP_ASM_HAVE_sec_sub_1
#define OPERATION_sec_sub_1 1
#include "mpn/generic/sec_aors_1.c"
#undef FNAME
#undef FNAME_itch
#undef OP_N
#undef OPERATION_sec_sub_1
#endif

#ifndef GMP_ASM_HAVE_sec_div_qr
#define OPERATION_sec_div_qr 1
#include "mpn/generic/sec_div.c"
#undef FNAME
#undef FNAME_itch
#undef Q
#undef RETTYPE
#undef OPERATION_sec_div_qr
#endif

#ifndef GMP_ASM_HAVE_sec_div_r
#define OPERATION_sec_div_r 1
#include "mpn/generic/sec_div.c"
#undef FNAME
#undef FNAME_itch
#undef Q
#undef RETTYPE
#undef OPERATION_sec_div_r
#endif

#ifndef GMP_ASM_HAVE_sec_pi1_div_qr
#define OPERATION_sec_pi1_div_qr 1
#include "mpn/generic/sec_pi1_div.c"
#undef FNAME
#undef Q
#undef RETTYPE
#undef OPERATION_sec_pi1_div_qr
#endif

#ifndef GMP_ASM_HAVE_sec_pi1_div_r
#define OPERATION_sec_pi1_div_r 1
#include "mpn/generic/sec_pi1_div.c"
#undef FNAME
#undef Q
#undef RETTYPE
#undef OPERATION_sec_pi1_div_r
#endif

#ifndef GMP_ASM_HAVE_hamdist
#define OPERATION_hamdist 1
#include "mpn/generic/popham.c"
#undef FNAME
#undef POPHAM
#undef OPERATION_hamdist
#endif

#ifndef GMP_ASM_HAVE_popcount
#define OPERATION_popcount 1
#include "mpn/generic/popham.c"
#undef FNAME
#undef POPHAM
#undef OPERATION_popcount
#endif

#ifndef GMP_ASM_HAVE_and_n
#define OPERATION_and_n
#include "mpn/generic/logops_n.c"
#undef func
#undef call
#undef OPERATION_and_n
#endif

#ifndef GMP_ASM_HAVE_andn_n
#define OPERATION_andn_n
#include "mpn/generic/logops_n.c"
#undef func
#undef call
#undef OPERATION_andn_n
#endif

#ifndef GMP_ASM_HAVE_nand_n
#define OPERATION_nand_n
#include "mpn/generic/logops_n.c"
#undef func
#undef call
#undef OPERATION_nand_n
#endif

#ifndef GMP_ASM_HAVE_ior_n
#define OPERATION_ior_n
#include "mpn/generic/logops_n.c"
#undef func
#undef call
#undef OPERATION_ior_n
#endif

#ifndef GMP_ASM_HAVE_iorn_n
#define OPERATION_iorn_n
#include "mpn/generic/logops_n.c"
#undef func
#undef call
#undef OPERATION_iorn_n
#endif

#ifndef GMP_ASM_HAVE_nior_n
#define OPERATION_nior_n
#include "mpn/generic/logops_n.c"
#undef func
#undef call
#undef OPERATION_nior_n
#endif

#ifndef GMP_ASM_HAVE_xor_n
#define OPERATION_xor_n
#include "mpn/generic/logops_n.c"
#undef func
#undef call
#undef OPERATION_xor_n
#endif

#ifndef GMP_ASM_HAVE_xnor_n
#define OPERATION_xnor_n
#include "mpn/generic/logops_n.c"
#undef func
#undef call
#undef OPERATION_xnor_n
#endif
