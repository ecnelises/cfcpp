/* cf-test
purpose = "Publish the feature-test values with the header"
clauses = ["meta.syn"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
static_assert(__cpp_impl_reflection == 202603L);
static_assert(__cpp_lib_reflection == 202603L);
static_assert(__cpp_lib_define_static == 202506L);
static_assert(__cpp_lib_is_structural == 202603L);
int main() { return 42; }
