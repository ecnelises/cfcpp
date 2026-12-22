/* cf-test
purpose = "Expose the C++26 constant wrapper revision through the standard headers"
clauses = ["version.syn","const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
#include <version>
static_assert(__cpp_lib_constant_wrapper == 202603L);
int main() { return 42; }
