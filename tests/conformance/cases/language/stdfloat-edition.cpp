/* cf-test
purpose = "Expose floating-point format macros only since C++23."
clauses = ["cpp.predefined"]
mode = "run"
result = 42
*/
#if __cplusplus < 202302L
#if defined(__STDCPP_FLOAT32_T__) || defined(__STDCPP_FLOAT64_T__)
#error unexpected predefined format
#endif
#else
#if __STDCPP_FLOAT32_T__ != 1 || __STDCPP_FLOAT64_T__ != 1
#error missing predefined format
#endif
#endif
int main() { return 42; }
