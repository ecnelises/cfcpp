/* cf-test
purpose = "Query the reflection type through its alias"
clauses = ["meta.reflection.traits"]
mode = "run"
result = 42
years = [26]
*/
#include <meta>
using namespace std::meta;
static_assert(is_reflection_type(^^info));
static_assert(is_structural_type(^^info));
int main() { return 42; }
