/* cf-test
purpose = "Publish the standard feature test value in supporting editions only"
clauses = ["cpp.predefined","dcl.fct"]
mode = "run"
result = 42
*/
#if __cplusplus >= 202302L
static_assert(__cpp_explicit_this_parameter == 202110L);
#elif defined(__cpp_explicit_this_parameter)
#error unexpected explicit object support
#endif
int main() { return 42; }
