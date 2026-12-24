/* cf-test
purpose = "Advertise auto conversions starting in C++23."
clauses = ["cpp.predefined", "expr.type.conv"]
mode = "run"
result = 42
*/
#if __cplusplus >= 202302L
static_assert(__cpp_auto_cast == 202110L);
#elif defined(__cpp_auto_cast)
#error auto casts require C++23
#endif
int main() { return 42; }
