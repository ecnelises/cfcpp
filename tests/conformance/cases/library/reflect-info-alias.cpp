/* cf-test
purpose = "The library alias names the type of the reflection operator"
clauses = ["meta.reflection.queries", "meta.syn"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
static_assert(is_same_type(^^std::meta::info, ^^decltype(^^::)));
static_assert(is_type_alias(^^std::meta::info));
int main() { return 42; }
