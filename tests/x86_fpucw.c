/* x86_fldcw / x86_fstcw for the test helpers (tests/misc.c uses them to
   switch the x87 rounding mode).

   Upstream gets these from tests/x86call.asm or amd64call.asm, which are
   m4 sources and come bundled with the calling-convention checker that this
   build doesn't use.  They are two instructions each, so they are simply
   written out here. */

void
x86_fldcw (unsigned short cw)
{
  __asm__ volatile ("fldcw %0" : : "m" (cw));
}

unsigned short
x86_fstcw (void)
{
  unsigned short cw;
  __asm__ volatile ("fnstcw %0" : "=m" (cw));
  return cw;
}
