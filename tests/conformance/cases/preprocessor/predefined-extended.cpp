/* cf-test
purpose = "Advertise the optional binary32 and binary64 extended types."
clauses = ["cpp.predefined"]
mode = "constexpr"
years = [23, 26]
*/
#if defined(__STDCPP_FLOAT16_T__) || defined(__STDCPP_BFLOAT16_T__) || defined(__STDCPP_FLOAT128_T__)
#error Unexpected extended representation
#endif
static_assert(__STDCPP_FLOAT32_T__ == 1);
static_assert(__STDCPP_FLOAT64_T__ == 1);
