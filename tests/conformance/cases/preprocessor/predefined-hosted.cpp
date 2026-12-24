/* cf-test
purpose = "Expose multi-thread capability in the hosted profile."
clauses = ["cpp.predefined"]
mode = "constexpr"
*/
#if __STDC_HOSTED__
#ifndef __STDCPP_THREADS__
#error Missing hosted thread support
#endif
static_assert(__STDCPP_THREADS__ == 1);
#else
#ifdef __STDCPP_THREADS__
#error Unexpected freestanding thread support
#endif
static_assert(__STDC_HOSTED__ == 0);
#endif
