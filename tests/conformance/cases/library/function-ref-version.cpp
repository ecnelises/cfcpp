/* cf-test
purpose = "The standard header exposes the C++26 function_ref feature-test macro"
clauses = ["func.wrap.ref.class","version.syn"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
#include <version>
static_assert(__cpp_lib_function_ref == 202604L);
int main() { return 42; }
