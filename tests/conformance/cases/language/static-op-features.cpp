/* cf-test
purpose = "Call and subscript feature-test macros identify the C++23 versions"
clauses = ["cpp.predefined","over.sub","over.call"]
mode = "run"
result = 42
years = [23,26]
*/
#if __cpp_static_call_operator != 202207L ||                                   \
    __cpp_multidimensional_subscript != 202211L
#error incorrect macro value
#endif
int main() { return 42; }
